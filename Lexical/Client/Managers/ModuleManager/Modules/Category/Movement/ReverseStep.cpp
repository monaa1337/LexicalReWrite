#include "ReverseStep.h"

ReverseStep::ReverseStep() : Module("ReverseStep", "Step but reverse", Category::MOVEMENT) {
}

void ReverseStep::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp) return;
	onNormalTick(lp);
}

void ReverseStep::onNormalTick(LocalPlayer* actor) {
	if (!actor || !Game::canUseMoveKeys()) return;
	StateVectorComponent* sv = actor->getStateVectorComponent();
	if (!sv) return;
	if (!Game::isKeyDown(VK_SPACE) && sv->velocity.y <= 0.f && sv->velocity.y > -0.5f) {
		sv->velocity.y = -0.5f;
	}
}