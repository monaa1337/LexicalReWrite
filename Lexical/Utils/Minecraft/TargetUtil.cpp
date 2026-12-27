#include "TargetUtil.h"
#include "../../SDK/Game.h"
#include "../../Client/Client.h"

static bool isLikelyValidActor(Actor* actor) {
	if (!actor)
		return false;
	uintptr_t ap = reinterpret_cast<uintptr_t>(actor);
	if (ap < 0x10000 || ap >= 0x00007FFFFFFFFFFF || (ap & 0x7) != 0)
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

static bool canSafelyCallGetNameTag(Actor* actor) {
	if (!Addresses::Actor_getNameTag || !isLikelyValidActor(actor))
		return false;
	const uint8_t* fn = reinterpret_cast<const uint8_t*>(Addresses::Actor_getNameTag);
	if (fn[5] != 0x48 || fn[6] != 0x8B || fn[7] != 0x81)
		return false;
	uint32_t disp = *reinterpret_cast<const uint32_t*>(fn + 8); // [rcx+disp32]
	if (disp > 0x4000)
		return false;
	__try {
		uintptr_t inner = *reinterpret_cast<uintptr_t*>(reinterpret_cast<uintptr_t>(actor) + disp);
		if (inner < 0x10000 || inner >= 0x00007FFFFFFFFFFF || (inner & 0x7) != 0)
			return false;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static std::string* safeGetNameTag(Actor* actor) {
	if (!canSafelyCallGetNameTag(actor))
		return nullptr;
	__try {
		return actor->getNameTag();
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return nullptr;
	}
}

bool TargetUtil::isTargetValid(Actor* target, bool isMob, float rangeCheck) {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (localPlayer == nullptr)
		return false;

	if (target == nullptr)
		return false;

	if (target == localPlayer)
		return false;

	if (!target->isAlive())
		return false;

	std::string* nameTag = safeGetNameTag(target);
	ActorTypeComponent* actorTypeComponent = target->getActorTypeComponent();
	bool hasKnownPlayerId = (actorTypeComponent != nullptr && actorTypeComponent->id == 319);

	AntiBot* antiBot = ModuleManager::getModule<AntiBot>();
	if (antiBot != nullptr && antiBot->isEnabled()) {
		if (nameTag != nullptr && (nameTag->length() <= 1 || nameTag->find("game selector") != std::string::npos)) return false;
		if (nameTag == nullptr && !hasKnownPlayerId) return false;
		AABBShapeComponent* shape = target->getAABBShapeComponent();
		if (shape != nullptr && shape->width >= 0.70f && shape->width <= 0.80f && shape->height >= 2.0f && shape->height <= 2.2f) return false;
	}

	if (actorTypeComponent == nullptr) {
		if (!isMob) {
			if (nameTag == nullptr || nameTag->empty())
				return false;
		}
	}
	else {
		uint32_t entityId = actorTypeComponent->id;

		if (!isMob) {
			if (entityId != 319)
				return false;

			if (nameTag != nullptr && nameTag->empty())
				return false;
		}
		else {
			static std::vector<uint32_t> bannedEntityId = {
				64,
				69,
				4194372,
				4194390,
				4194405,
				95,
				12582992,
				4194385,
				4194447,
				4194393,
				4194395,
				72,
				4194391,
				77,
				12582985,
				66,
				65,
			};

			for (uint32_t i : bannedEntityId) {
				if (entityId == i)
					return false;
			}
		}
	}

	if ((localPlayer->getPos().dist(target->getPos())) > rangeCheck)
		return false;

	return true;
}
bool TargetUtil::sortByDist(Actor* a1, Actor* a2) {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp || !a1 || !a2)
		return false;
	Vec3<float> lpPos = lp->getPos();
	return ((a1->getPos().dist(lpPos)) < (a2->getPos().dist(lpPos)));
}