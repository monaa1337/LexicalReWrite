#include "AirJump.h"

AirJump::AirJump() : Module("AirJump", "Allow you to jump even you're not on the ground", Category::MOVEMENT) {
}

void AirJump::onClientTick() {
	static bool wasSpaceDown = false;
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp || !Game::canUseMoveKeys()) {
		wasSpaceDown = false;
		return;
	}
	bool spaceDown = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;
	if (spaceDown && !wasSpaceDown) {
		StateVectorComponent* sv = lp->getStateVectorComponent();
		if (sv) {
			sv->velocity.y = 0.42f;
		}
	}
	wasSpaceDown = spaceDown;
}