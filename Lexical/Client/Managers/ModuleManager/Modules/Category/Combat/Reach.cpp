#include "Reach.h"
#include "../../../../../../Utils/Logger.h"

Reach::Reach() : Module("Reach", "Extend reach.", Category::COMBAT) {
	registerSetting(new SliderSetting<float>("Reach", "NULL", &reachValue, 4.0f, 3.0f, 10.0f));
}

void Reach::onEnable() {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
	logF("[Reach] enabled via GetPickRangeHook value=%.2f", reachValue);
#endif
}

void Reach::onDisable() {
}

void Reach::onClientTick() {
}

void Reach::onNormalTick(LocalPlayer* localPlayer) {
}
