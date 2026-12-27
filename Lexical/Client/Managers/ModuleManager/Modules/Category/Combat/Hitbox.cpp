#include "Hitbox.h"
#include <algorithm>
#include <unordered_set>

static bool isValidActorInstance(Actor* actor) {
	if (!actor)
		return false;
	uintptr_t ap = reinterpret_cast<uintptr_t>(actor);
	if (!EnttLookup::isReadableRange(ap, Offsets::Actor::entityId + sizeof(uint32_t)))
		return false;
	static uintptr_t mcBase = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
	__try {
		uintptr_t vt = *reinterpret_cast<uintptr_t*>(ap);
		return mcBase != 0 && vt >= mcBase && vt < (mcBase + 0x16000000);
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static bool isBannedMobId(uint32_t id) {
	switch (id) {
	case 64:
	case 65:
	case 66:
	case 69:
	case 72:
	case 77:
	case 95:
	case 4194372:
	case 4194385:
	case 4194390:
	case 4194391:
	case 4194393:
	case 4194395:
	case 4194405:
	case 4194447:
	case 12582985:
	case 12582992:
		return true;
	default:
		return false;
	}
}

static bool isEligibleHitboxEntity(Actor* entity, LocalPlayer* lp, bool includeMobs) {
	if (!entity || entity == lp || !isValidActorInstance(entity))
		return false;
	ActorTypeComponent* typeComp = entity->getActorTypeComponent();
	if (!typeComp)
		return includeMobs;
	uint32_t id = typeComp->id;
	if (id == 319)
		return true;
	if (!includeMobs)
		return false;
	return !isBannedMobId(id);
}

static bool tryWriteShape(AABBShapeComponent* shape, const Vec3<float>& pos, float w, float h) {
	if (!shape || !EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(shape), sizeof(AABBShapeComponent)))
		return false;
	__try {
		if (!std::isfinite(shape->aabb.size.x) || !std::isfinite(shape->aabb.size.y))
			return false;
		if (fabsf(shape->aabb.size.x - w) < 0.001f && fabsf(shape->aabb.size.y - h) < 0.001f)
			return false;
		float halfW = w * 0.5f;
		shape->aabb.size.x = w;
		shape->aabb.size.y = h;
		shape->aabb.lower = Vec3<float>(pos.x - halfW, pos.y, pos.z - halfW);
		shape->aabb.upper = Vec3<float>(pos.x + halfW, pos.y + h, pos.z + halfW);
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static bool tryReadOriginalSize(AABBShapeComponent* shape, float& outW, float& outH) {
	if (!shape || !EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(shape), sizeof(AABBShapeComponent)))
		return false;
	__try {
		float w = shape->aabb.size.x;
		float h = shape->aabb.size.y;
		if (!std::isfinite(w) || !std::isfinite(h) || w <= 0.05f || h <= 0.05f || w > 10.f || h > 10.f)
			return false;
		outW = w;
		outH = h;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

Hitbox::Hitbox() : Module("Hitbox", "Increase hitbox size of entities", Category::COMBAT) {
	registerSetting(new SliderSetting<float>("Height", "NULL", &height, height, 1.8f, 4.f));
	registerSetting(new SliderSetting<float>("Width", "NULL", &width, width, 0.6f, 4.f));
	registerSetting(new BoolSetting("Mobs", "NULL", &includeMobs, includeMobs));
}

void Hitbox::restoreSingle(Actor* entity, const OriginalSize& orig) {
	if (!isValidActorInstance(entity))
		return;
	StateVectorComponent* sv = entity->getStateVectorComponent();
	AABBShapeComponent* shape = entity->getAABBShapeComponent();
	if (!sv || !shape)
		return;
	Vec3<float> pos = sv->pos;
	if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(pos.z))
		return;
	tryWriteShape(shape, pos, orig.width, orig.height);
}

void Hitbox::restoreAll(Level* level) {
	std::unordered_map<Actor*, OriginalSize> snapshot;
	{
		std::lock_guard<std::mutex> lock(cacheMutex);
		if (originalSizes.empty())
			return;
		snapshot.swap(originalSizes);
	}
	if (!level)
		return;
	const auto& actors = level->getRuntimeActorListRef();
	for (Actor* entity : actors) {
		auto it = snapshot.find(entity);
		if (it != snapshot.end()) {
			restoreSingle(entity, it->second);
		}
	}
}

void Hitbox::onDisable() {
	LocalPlayer* lp = Game::getLocalPlayer();
	Level* lvl = lp ? lp->level : nullptr;
	restoreAll(lvl);
}

void Hitbox::onClientTick() {
	static ULONGLONG lastTickMs = 0;
	ULONGLONG now = GetTickCount64();
	if ((now - lastTickMs) < 20)
		return;
	lastTickMs = now;
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	onNormalTick(lp);
}

void Hitbox::onNormalTick(LocalPlayer* localPlayer) {
	if (!localPlayer || !localPlayer->level)
		return;
	StateVectorComponent* lpSv = localPlayer->getStateVectorComponent();
	if (!lpSv)
		return;
	Vec3<float> lpPos = lpSv->pos;
	if (!std::isfinite(lpPos.x) || !std::isfinite(lpPos.y) || !std::isfinite(lpPos.z))
		return;

	float clampedW = (width < 0.6f) ? 0.6f : (width > 4.0f ? 4.0f : width);
	float clampedH = (height < 1.8f) ? 1.8f : (height > 4.0f ? 4.0f : height);
	const float maxDistSq = 256.f;

	const auto& actors = localPlayer->level->getRuntimeActorListRef();
	std::unordered_set<Actor*> activeSet;
	activeSet.reserve(actors.size());

	for (Actor* entity : actors) {
		if (!isEligibleHitboxEntity(entity, localPlayer, includeMobs))
			continue;
		StateVectorComponent* sv = entity->getStateVectorComponent();
		if (!sv)
			continue;
		Vec3<float> pos = sv->pos;
		if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(pos.z))
			continue;
		if (fabsf(pos.x) > 3e7f || fabsf(pos.y) > 3e5f || fabsf(pos.z) > 3e7f)
			continue;
		float dx = pos.x - lpPos.x;
		float dy = pos.y - lpPos.y;
		float dz = pos.z - lpPos.z;
		if ((dx * dx + dy * dy + dz * dz) > maxDistSq)
			continue;

		AABBShapeComponent* shape = entity->getAABBShapeComponent();
		if (!shape)
			continue;

		activeSet.insert(entity);
		{
			std::lock_guard<std::mutex> lock(cacheMutex);
			if (originalSizes.find(entity) == originalSizes.end()) {
				float origW = 0.f;
				float origH = 0.f;
				if (tryReadOriginalSize(shape, origW, origH)) {
					originalSizes.emplace(entity, OriginalSize{ origW, origH });
				}
			}
		}

		tryWriteShape(shape, pos, clampedW, clampedH);
	}

	std::vector<std::pair<Actor*, OriginalSize>> toRestore;
	{
		std::lock_guard<std::mutex> lock(cacheMutex);
		for (auto it = originalSizes.begin(); it != originalSizes.end();) {
			if (activeSet.find(it->first) == activeSet.end()) {
				toRestore.emplace_back(it->first, it->second);
				it = originalSizes.erase(it);
			}
			else {
				++it;
			}
		}
	}

	if (!toRestore.empty()) {
		std::unordered_set<Actor*> present(actors.begin(), actors.end());
		for (const auto& pair : toRestore) {
			if (present.find(pair.first) != present.end()) {
				restoreSingle(pair.first, pair.second);
			}
		}
	}
}
