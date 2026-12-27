#include "Reach.h"
#include "../../../../../../SDK/Signatures.hpp"
#include "../../../../../../SDK/World/EnttLookup.h"
#include "../../../../../../Utils/Logger.h"
#include <cmath>

static bool isValidSurvivalReachPtr(float* addr) {
	if (!addr)
		return false;
	if (!EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(addr), sizeof(float)))
		return false;
	__try {
		float val = *addr;
		return std::isfinite(val) && val >= 2.5f && val <= 12.0f;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

Reach::Reach() : Module("Reach", "Extend reach.", Category::COMBAT) {
	registerSetting(new SliderSetting<float>("Reach", "NULL", &reachValue, 7.f, 3.f, 10.f));
}
void writeToProtectedAddr(float* addr, float value)
{
	if (!isValidSurvivalReachPtr(addr))
		return;
	DWORD oldProtect;
	if (VirtualProtect(addr, sizeof(float), PAGE_EXECUTE_READWRITE, &oldProtect)) {
		*addr = value;
		VirtualProtect(addr, sizeof(float), oldProtect, &oldProtect);
	}
}

void Reach::onEnable() {
	if (SurvivalreachPtr != nullptr) {
		writeToProtectedAddr(SurvivalreachPtr, reachValue);
	}
}

void Reach::onDisable() {
	if (SurvivalreachPtr != nullptr) {
		writeToProtectedAddr(SurvivalreachPtr, 3.0f);
	}
}

void Reach::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	onNormalTick(lp);
}

void Reach::onNormalTick(LocalPlayer* localPlayer) {
	static bool triedScan = false;
	if (!triedScan && SurvivalreachPtr == nullptr) {
		triedScan = true;
		uintptr_t survivalReachSig = Signatures::scanPattern(Signatures::Patterns::SurvivalReach);
		if (survivalReachSig != 0) {
			survivalReachSig += 4;
			int offset = *reinterpret_cast<int*>(survivalReachSig);
			float* candidate = reinterpret_cast<float*>(survivalReachSig + offset + 4);
			if (isValidSurvivalReachPtr(candidate)) {
				SurvivalreachPtr = candidate;
			}
		}
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		logF("[Reach] SurvivalreachPtr=%p", (void*)SurvivalreachPtr);
#endif
	}

	if (SurvivalreachPtr != nullptr) {
		writeToProtectedAddr(SurvivalreachPtr, reachValue);
	}
}
