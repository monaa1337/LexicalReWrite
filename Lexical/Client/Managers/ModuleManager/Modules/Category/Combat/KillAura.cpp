#include "KillAura.h"
#include "../../../../../../SDK/Network/Packet/PlayerActionPacket.h"
#include "../../../../../../Utils/Logger.h"
int seleelc = 0;
KillAura::KillAura() : Module("KillAura", "Attacks entities around you", Category::COMBAT) {
	registerSetting(new PageSetting("Page", "Module Page", { "Target", "Attack", "Weapon" }, &seleelc));
	this->modulePagePtr = &seleelc;
	registerSetting(new SliderSetting<float>("Range", "Range in which targets will be hit", &range, 5.f, 3.f, 40.f, 0));
	registerSetting(new SliderSetting<float>("WallRange", "Range in which targets will be hit through walls", &wallRange, 0.f, 0.f, 40.f, 0));
	registerSetting(new BoolSetting("Mobs", "Attack Mobs", &includeMobs, false, 0));

	registerSetting(new SliderSetting<int>("Interval", "Attack delay", &interval, 1, 0, 20, 1));
	registerSetting(new SliderSetting<int>("Multiplier", "Number of attacks per tick", &multiplier, 1, 1, 5, 1));
	registerSetting(new EnumSetting("Rotations", "Rotates to the targets", { "None", "Silent", "Strafe", "Short" }, &rotMode, 1, 1));
	registerSetting(new EnumSetting("HitType", "Hit mode", { "Single", "Multi" }, &hitType, 0, 1));
	registerSetting(new SliderSetting<int>("HitChance", "Chance to hit", &hitChance, 100, 0, 100, 1));

	registerSetting(new EnumSetting("Weapon", "Auto switch to best weapon", { "None", "Switch", "Spoof" }, &autoWeaponMode, 0, 2));
}


std::string KillAura::getModeText() {
	return hitType == 0 ? "Single" : "Multi";
}

void KillAura::onDisable() {
	targetList.clear();
	oTick = 0;
	shouldRot = false;
}

void KillAura::onEnable() {
	targetList.clear();
	oTick = 0;
	shouldRot = false;
}

bool KillAura::sortByDist(Actor* a1, Actor* a2) {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp || !a1 || !a2)
		return false;
	Vec3<float> lpPos = lp->getPos();
	Vec3<float> d1 = a1->getPos().sub(lpPos);
	Vec3<float> d2 = a2->getPos().sub(lpPos);
	return (d1.x * d1.x + d1.y * d1.y + d1.z * d1.z) < (d2.x * d2.x + d2.y * d2.y + d2.z * d2.z);
}

int KillAura::getBestWeaponSlot(Actor* target) {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (!localPlayer || !localPlayer->playerInventory || !Addresses::Actor_calculateAttackDamage)
		return localPlayer && localPlayer->playerInventory ? localPlayer->playerInventory->selectedSlot : 0;
	float bestDamage = 0.f;
	int bestSlot = localPlayer->playerInventory->selectedSlot;
	int origSlot = bestSlot;

	for (int i = 0; i < 9; i++) {
		localPlayer->playerInventory->selectedSlot = i;
		float dmg = localPlayer->calculateAttackDamage(target);
		if (dmg > bestDamage) {
			bestDamage = dmg;
			bestSlot = i;
		}
	}
	localPlayer->playerInventory->selectedSlot = origSlot;
	return bestSlot;
}

static bool isValidEntityForAttack(LocalPlayer* localPlayer, Actor* target) {
	if (!localPlayer || !target || target == localPlayer)
		return false;
	if (!EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(target), Offsets::Actor::stateVector + sizeof(uintptr_t)))
		return false;
	static uintptr_t mcBase = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
	__try {
		uintptr_t vt = *reinterpret_cast<uintptr_t*>(target);
		if (!mcBase || vt < mcBase || vt >= (mcBase + 0x16000000))
			return false;
		if (target->level != localPlayer->level)
			return false;
		return target->getStateVectorComponent() != nullptr;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static GameMode* getActiveGameMode(LocalPlayer* localPlayer) {
	if (!localPlayer)
		return nullptr;
	static LocalPlayer* lastLp = nullptr;
	if (localPlayer != lastLp) {
		lastLp = localPlayer;
		Game::liveGameMode = nullptr;
	}
	GameMode* gm = Game::liveGameMode;
	if (gm && EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(gm), 0x18)) {
		__try {
			if (gm->player == localPlayer)
				return gm;
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
		}
	}
	return localPlayer->resolveGameMode();
}

static void safeAttackActor(LocalPlayer* localPlayer, Actor* target) {
	if (!isValidEntityForAttack(localPlayer, target))
		return;
	GameMode* gm = getActiveGameMode(localPlayer);
	if (!gm || !EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(gm), 0x18))
		return;
	__try {
		if (gm->player != localPlayer)
			return;
		Vec3<float> hitPos = target->getPos();
		gm->attackAt(target, hitPos);
		localPlayer->swing();
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
	}
}

void KillAura::Attack(Actor* target) {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (!localPlayer || !target || !getActiveGameMode(localPlayer))
		return;
	if (rand() % 100 < hitChance) {
		safeAttackActor(localPlayer, target);
	}
}

void KillAura::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	onNormalTick(lp);
	onUpdateRotation(lp);
}

void KillAura::onNormalTick(LocalPlayer* localPlayer) {
	if (!localPlayer || !Game::clientInstance)
		return;
	Level* level = localPlayer->level;
	GameMode* gm = getActiveGameMode(localPlayer);
	if (!level || !gm) {
		targetList.clear();
		shouldRot = false;
		return;
	}
	BlockSource* region = Game::clientInstance->getRegion();
	targetList.clear();

	Vec3<float> lpPos = localPlayer->getPos();
	Vec3<float> lpEye = localPlayer->getEyePos();
	const auto& actors = level->getRuntimeActorListRef();
	for (Actor* entity : actors) {
		if (!entity || entity == localPlayer)
			continue;
		if (!TargetUtil::isTargetValid(entity, includeMobs, range))
			continue;
		float checkRange = range;
		if (region && Addresses::BlockSource_getSeenPercent != 0) {
			AABBShapeComponent* shape = entity->getAABBShapeComponent();
			if (shape && region->getSeenPercent(lpEye, shape->aabb) == 0.0f) {
				checkRange = wallRange;
			}
		}
		Vec3<float> ePos = entity->getPos();
		float dx = ePos.x - lpPos.x;
		float dy = ePos.y - lpPos.y;
		float dz = ePos.z - lpPos.z;
		if ((dx * dx + dy * dy + dz * dz) <= (checkRange * checkRange))
			targetList.push_back(entity);
	}

	if (targetList.empty()) {
		shouldRot = false;
		if (oTick < INT_MAX)
			oTick++;
		return;
	}

	std::sort(targetList.begin(), targetList.end(), [&lpPos](Actor* a1, Actor* a2) {
		Vec3<float> d1 = a1->getPos().sub(lpPos);
		Vec3<float> d2 = a2->getPos().sub(lpPos);
		return (d1.x * d1.x + d1.y * d1.y + d1.z * d1.z) < (d2.x * d2.x + d2.y * d2.y + d2.z * d2.z);
	});

	int oldSlot = localPlayer->playerInventory ? localPlayer->playerInventory->selectedSlot : 0;
	if (autoWeaponMode != 0 && localPlayer->playerInventory)
		localPlayer->playerInventory->selectedSlot = getBestWeaponSlot(targetList[0]);

	Vec3<float> aimPos = targetList[0]->getEyePos();
	AABBShapeComponent* targetShape = targetList[0]->getAABBShapeComponent();
	if (targetShape)
		aimPos.y = targetShape->aabb.getCenter().y;
	rotationAngle = lpEye.CalcAngle(aimPos);
	shouldRot = true;

	if (oTick >= interval) {
		if (hitType == 1) {
			for (Actor* target : targetList)
				for (int i = 0; i < multiplier; ++i)
					Attack(target);
		}
		else {
			for (int i = 0; i < multiplier; ++i)
				Attack(targetList[0]);
		}
		oTick = 0;
	}
	else {
		if (oTick < INT_MAX)
			oTick++;
	}
	if (autoWeaponMode == 2 && localPlayer->playerInventory)
		localPlayer->playerInventory->selectedSlot = oldSlot;
}

void KillAura::onUpdateRotation(LocalPlayer* localPlayer) {
	if (!shouldRot || rotMode == 0 || !localPlayer || targetList.empty()) return;
	ActorRotationComponent* rotation = localPlayer->getActorRotationComponent();
	if (!rotation) return;
	MobBodyRotationComponent* bodyRot = localPlayer->getMobBodyRotationComponent();
	ActorHeadRotationComponent* headRot = localPlayer->getActorHeadRotationComponent();
	if (rotMode == 3) {
		Vec3<float> aimPos = targetList[0]->getEyePos();
		AABBShapeComponent* targetShape = targetList[0]->getAABBShapeComponent();
		if (targetShape)
			aimPos.y = targetShape->aabb.getCenter().y;
		rotationAngle = localPlayer->getEyePos().CalcAngle(aimPos);
	}
	if (rotMode == 2 || rotMode == 3) {
		rotation->presentRot.y = rotationAngle.y;
		rotation->presentRot.x = rotationAngle.x;
		if (bodyRot) bodyRot->bodyYaw = rotationAngle.y;
		if (headRot) headRot->headYaw = rotationAngle.y;
	}
}

void KillAura::onSendPacket(Packet* packet) {
	if (!shouldRot || rotMode == 0 || !packet || packet->getId() != PacketID::PlayerAuthInput) return;

	PlayerAuthInputPacket* paip = static_cast<PlayerAuthInputPacket*>(packet);
	paip->rotation.x = rotationAngle.x;
	paip->rotation.y = rotationAngle.y;
	paip->headYaw = rotationAngle.y;
}
