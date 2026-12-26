#include "Step.h"
#include "../../../../../../SDK/World/EnttLookup.h"

Step::Step() : Module("Step", "Stepping on blocks", Category::MOVEMENT) {
	registerSetting(new SliderSetting<int>("Step value", "NULL", &value, 2, 2, 5));
}

void Step::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	onNormalTick(lp);
}

void Step::onNormalTick(LocalPlayer* localPlayer) {
	if (!localPlayer)
		return;
	MaxAutoStepComponent* step = EnttLookup::tryGet<MaxAutoStepComponent>(localPlayer, EnttLookup::HASH_MAX_AUTO_STEP);
	if (!step)
		return;
	__try {
		step->maxAutoStep = (float)value;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
	}
}

void Step::onDisable() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	MaxAutoStepComponent* step = EnttLookup::tryGet<MaxAutoStepComponent>(lp, EnttLookup::HASH_MAX_AUTO_STEP);
	if (!step)
		return;
	__try {
		step->maxAutoStep = 0.5625f;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
	}
}