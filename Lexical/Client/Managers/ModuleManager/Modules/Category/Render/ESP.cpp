#include "ESP.h"

ESP::ESP() : Module("ESP", "Highlights player/entity", Category::RENDER) {
	registerSetting(new ColorSetting("Color", "NULL", &color, UIColor(255, 255, 255), false));
	registerSetting(new SliderSetting<int>("Alpha", "NULL", &alpha, 40, 0, 255));
	registerSetting(new SliderSetting<int>("LineAlpha", "NULL", &lineAlpha, 135, 0, 255));
	registerSetting(new BoolSetting("Mobs", "NULL", &mobs, false));
}

static bool safeReadEspAABB(Actor* actor, AABB& outAabb) {
	if (!actor || reinterpret_cast<uintptr_t>(actor) < 0x10000)
		return false;
	AABBShapeComponent* shape = actor->getAABBShapeComponent();
	if (!shape)
		return false;
	__try {
		outAabb = shape->aabb;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static bool safeEspW2S(ClientInstance* ci, const Vec3<float>& worldPos, Vec2<float>& screenPos) {
	if (!ci)
		return false;
	__try {
		return ci->WorldToScreen(worldPos, screenPos);
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

void ESP::onLevelRender() {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (!localPlayer || !localPlayer->level || !MCR::screenCtx || !MCR::tessellator || !MCR::blendMaterial)
		return;
	for (auto& entity : localPlayer->level->getRuntimeActorList()) {
		if (!entity) continue;
		if (TargetUtil::isTargetValid(entity, mobs)) {
			AABB box;
			if (!safeReadEspAABB(entity, box)) continue;
			MCR::drawBox3dFilled(box, UIColor(color.r, color.g, color.b, alpha), UIColor(color.r, color.g, color.b, lineAlpha));
		}
	}
}

void ESP::onD2DRender() {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	ClientInstance* ci = Game::clientInstance;
	if (!localPlayer || !ci || !localPlayer->level)
		return;

	for (auto& entity : localPlayer->level->getRuntimeActorList()) {
		if (!entity || entity == localPlayer) continue;
		if (!TargetUtil::isTargetValid(entity, mobs)) continue;
		AABB box;
		if (!safeReadEspAABB(entity, box)) continue;

		Vec3<float> corners[8] = {
			{ box.lower.x, box.lower.y, box.lower.z },
			{ box.upper.x, box.lower.y, box.lower.z },
			{ box.lower.x, box.upper.y, box.lower.z },
			{ box.upper.x, box.upper.y, box.lower.z },
			{ box.lower.x, box.lower.y, box.upper.z },
			{ box.upper.x, box.lower.y, box.upper.z },
			{ box.lower.x, box.upper.y, box.upper.z },
			{ box.upper.x, box.upper.y, box.upper.z }
		};

		float minX = FLT_MAX, minY = FLT_MAX, maxX = -FLT_MAX, maxY = -FLT_MAX;
		int projected = 0;
		for (int i = 0; i < 8; i++) {
			Vec2<float> sp;
			if (safeEspW2S(ci, corners[i], sp)) {
				if (sp.x < minX) minX = sp.x;
				if (sp.y < minY) minY = sp.y;
				if (sp.x > maxX) maxX = sp.x;
				if (sp.y > maxY) maxY = sp.y;
				projected++;
			}
		}

		if (projected > 0 && maxX > minX && maxY > minY) {
			Vec4<float> rect(minX, minY, maxX, maxY);
			D2D::fillRectangle(rect, UIColor(color.r, color.g, color.b, alpha));
			D2D::drawRectangle(rect, UIColor(color.r, color.g, color.b, lineAlpha), 1.5f);
		}
	}
}