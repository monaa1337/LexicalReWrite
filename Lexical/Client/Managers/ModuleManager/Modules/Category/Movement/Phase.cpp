#include "Phase.h"
#include "../../../../../../SDK/World/EnttLookup.h"
#include "../../../../../../Utils/Logger.h"

Phase::Phase() : Module("Phase", "Allow you walk through blocks/walls", Category::MOVEMENT) {
}

static bool tryApplyPhaseAABB(LocalPlayer* lp, float& origHeight, bool& hasOrigHeight, float& outLowerY, float& outUpperY) {
	if (!lp || !EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(lp), sizeof(void*)))
		return false;
	__try {
		StateVectorComponent* stateVec = lp->getStateVectorComponent();
		if (!stateVec || !EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(stateVec), sizeof(StateVectorComponent)))
			return false;
		AABBShapeComponent* aabbShape = lp->getAABBShapeComponent();
		if (!aabbShape || !EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(aabbShape), sizeof(AABBShapeComponent)))
			return false;
		AABB& aabb = aabbShape->aabb;
		float h = aabb.upper.y - aabb.lower.y;
		if (!hasOrigHeight && h > 0.1f && h < 10.0f) {
			origHeight = h;
			hasOrigHeight = true;
		}
		aabb.upper.y = aabb.lower.y;
		aabb.size.y = 0.0f;
		outLowerY = aabb.lower.y;
		outUpperY = aabb.upper.y;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static bool tryRestorePhaseAABB(LocalPlayer* lp, float origHeight) {
	if (!lp || !EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(lp), sizeof(void*)))
		return false;
	__try {
		AABBShapeComponent* aabbShape = lp->getAABBShapeComponent();
		if (!aabbShape || !EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(aabbShape), sizeof(AABBShapeComponent)))
			return false;
		AABB& aabb = aabbShape->aabb;
		aabb.upper.y = aabb.lower.y + origHeight;
		aabb.size.y = origHeight;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

void Phase::onDisable() {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (localPlayer != nullptr) {
		tryRestorePhaseAABB(localPlayer, origHeight);
	}
	hasOrigHeight = false;
}

void Phase::onClientTick() {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (localPlayer == nullptr)
		return;
	onNormalTick(localPlayer);
}

void Phase::onNormalTick(LocalPlayer* localPlayer) {
	if (localPlayer == nullptr)
		return;
	float lowerY = 0.f;
	float upperY = 0.f;
	if (!tryApplyPhaseAABB(localPlayer, origHeight, hasOrigHeight, lowerY, upperY))
		return;
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
	static int logTick = 0;
	if (++logTick >= 60) {
		logTick = 0;
		logF("[Phase] lp=%p lowerY=%.2f upperY=%.2f", (void*)localPlayer, lowerY, upperY);
	}
#endif
}

void Phase::onLevelTick(Level* level) {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (localPlayer == nullptr)
		return;
	onNormalTick(localPlayer);
}