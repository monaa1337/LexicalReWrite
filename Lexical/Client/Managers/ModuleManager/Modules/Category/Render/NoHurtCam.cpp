#include "NoHurtCam.h"
#include "../../../../../../SDK/World/EnttLookup.h"

static void tryClearHurtTime(MobHurtTimeComponent* comp) {
	if (!comp)
		return;
	__try {
		if (comp->hurtTime > 0)
			comp->hurtTime = 0;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
	}
}

NoHurtCam::NoHurtCam() : Module("NoHurtCam", "Remove hurt camera effect", Category::RENDER) {
}

void NoHurtCam::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	MobHurtTimeComponent* hurt = EnttLookup::tryGet<MobHurtTimeComponent>(lp, EnttLookup::HASH_MOB_HURT_TIME);
	tryClearHurtTime(hurt);
}