#include "Reach.h"
#include "../../../../../../SDK/Signatures.hpp"

Reach::Reach() : Module("Reach", "Extend reach.", Category::COMBAT) {
	registerSetting(new SliderSetting<float>("Reach", "NULL", &reachValue, 7.f, 3.f, 10.f));
}
void writeToProtectedAddr(float* addr, float value)
{
	DWORD oldProtect;
	VirtualProtect(addr, sizeof(float), PAGE_EXECUTE_READWRITE, &oldProtect);
	*addr = value;
	VirtualProtect(addr, sizeof(float), oldProtect, &oldProtect);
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
	if (SurvivalreachPtr == nullptr) {
		uintptr_t survivalReachSig = Signatures::scanPattern(Signatures::Patterns::SurvivalReach);
		if (survivalReachSig == 0)
			return;
		survivalReachSig += 4;
		int offset = *reinterpret_cast<int*>(survivalReachSig);
		SurvivalreachPtr = reinterpret_cast<float*>(survivalReachSig + offset + 4);
	}

	if (SurvivalreachPtr != nullptr) {
		writeToProtectedAddr(SurvivalreachPtr, reachValue);
	}
}
