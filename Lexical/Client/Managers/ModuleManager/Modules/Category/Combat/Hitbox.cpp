#include "Hitbox.h"

Hitbox::Hitbox() : Module("Hitbox", "Increase hitbox size of entities", Category::COMBAT) {
	registerSetting(new SliderSetting<float>("Height", "NULL", &height, height, 1.8f, 5.f));
	registerSetting(new SliderSetting<float>("Width", "NULL", &width, width, 0.6f, 5.f));
	registerSetting(new BoolSetting("Mobs", "NULL", &includeMobs, includeMobs));
}

void Hitbox::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	onNormalTick(lp);
}

void Hitbox::onNormalTick(LocalPlayer* localPlayer) {
	if (!localPlayer)
		return;
	Level* level = localPlayer->level;
	if (level == nullptr)
		return;

	const auto& actors = level->getRuntimeActorListRef();
	for (Actor* entity : actors) {
		if (!entity || entity == localPlayer)
			continue;
		if (!TargetUtil::isTargetValid(entity, includeMobs))
			continue;
		AABBShapeComponent* shape = entity->getAABBShapeComponent();
		if (!shape)
			continue;
		Vec3<float> eyePos = entity->getEyePos();
		float halfW = width * 0.5f;
		float feetY = eyePos.y - 1.62f;
		__try {
			shape->width = width;
			shape->height = height;
			shape->aabb.lower = Vec3<float>(eyePos.x - halfW, feetY, eyePos.z - halfW);
			shape->aabb.upper = Vec3<float>(eyePos.x + halfW, feetY + height, eyePos.z + halfW);
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
		}
	}
}