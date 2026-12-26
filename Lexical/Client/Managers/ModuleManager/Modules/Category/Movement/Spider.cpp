#include "Spider.h"
#include "../../../../../../SDK/World/EnttLookup.h"

Spider::Spider() : Module("Spider", "Climb walls like a spider", Category::MOVEMENT) {
	registerSetting(new SliderSetting<float>("Speed", "NULL", &speed, 0.5f, 0.1f, 1.f));
}

void Spider::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	onNormalTick(lp);
}

void Spider::onNormalTick(LocalPlayer* localPlayer) {
	if (!localPlayer)
		return;
	StateVectorComponent* sv = localPlayer->getStateVectorComponent();
	if (!sv)
		return;
	bool collided = EnttLookup::hasFlag(localPlayer, EnttLookup::HASH_HORIZONTAL_COLLISION);
	if (collided) {
		sv->velocity.y = speed;
		wasHorizontalCollision = true;
	}
	else if (wasHorizontalCollision) {
		sv->velocity.y = 0.f;
		wasHorizontalCollision = false;
	}
}