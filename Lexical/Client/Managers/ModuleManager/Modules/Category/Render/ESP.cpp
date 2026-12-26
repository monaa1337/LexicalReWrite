#include "ESP.h"

ESP::ESP() : Module("ESP", "Highlights player/entity", Category::RENDER) {
	registerSetting(new ColorSetting("Color", "NULL", &color, UIColor(255, 255, 255), false));
	registerSetting(new SliderSetting<int>("Alpha", "NULL", &alpha, 40, 0, 255));
	registerSetting(new SliderSetting<int>("LineAlpha", "NULL", &lineAlpha, 135, 0, 255));
	registerSetting(new BoolSetting("Mobs", "NULL", &mobs, false));
}

static bool safeReadEspBox(Actor* actor, AABB& outAabb) {
	if (!actor || reinterpret_cast<uintptr_t>(actor) < 0x10000)
		return false;
	__try {
		Vec3<float> eyePos = actor->getEyePos();
		if (!std::isfinite(eyePos.x) || !std::isfinite(eyePos.y) || !std::isfinite(eyePos.z))
			return false;
		float halfW = 0.32f;
		float height = 1.82f;
		AABBShapeComponent* shape = actor->getAABBShapeComponent();
		if (shape && std::isfinite(shape->width) && shape->width > 0.1f && shape->width < 4.0f) {
			halfW = shape->width * 0.5f;
		}
		if (shape && std::isfinite(shape->height) && shape->height > 0.2f && shape->height < 5.0f) {
			height = shape->height;
		}
		float feetY = eyePos.y - 1.62f;
		outAabb.lower = Vec3<float>(eyePos.x - halfW, feetY, eyePos.z - halfW);
		outAabb.upper = Vec3<float>(eyePos.x + halfW, feetY + height, eyePos.z + halfW);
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
	const auto& actors = localPlayer->level->getRuntimeActorListRef();
	Vec3<float> lpPos = localPlayer->getPos();
	for (Actor* entity : actors) {
		if (!entity || entity == localPlayer) continue;
		if (!TargetUtil::isTargetValid(entity, mobs, 128.f)) continue;
		AABB box;
		if (!safeReadEspBox(entity, box)) continue;
		if (lpPos.dist(box.lower) > 128.f) continue;
		MCR::drawBox3dFilled(box, UIColor(color.r, color.g, color.b, alpha), UIColor(color.r, color.g, color.b, lineAlpha));
	}
}

void ESP::onD2DRender() {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (!localPlayer || !localPlayer->level)
		return;

	Vec2<float> screenSize = D2D::getWindowSize();
	if (screenSize.x <= 0.f || screenSize.y <= 0.f)
		return;

	const float maxBoxW = screenSize.x * 0.65f;
	const float maxBoxH = screenSize.y * 0.90f;
	const auto& actors = localPlayer->level->getRuntimeActorListRef();

	for (Actor* entity : actors) {
		if (!entity || entity == localPlayer) continue;
		if (!TargetUtil::isTargetValid(entity, mobs, 128.f)) continue;
		AABB box;
		if (!safeReadEspBox(entity, box)) continue;
		if (!std::isfinite(box.lower.x) || !std::isfinite(box.upper.y)) continue;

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
			if (MCR::projectPoint(corners[i], sp)) {
				if (sp.x < minX) minX = sp.x;
				if (sp.y < minY) minY = sp.y;
				if (sp.x > maxX) maxX = sp.x;
				if (sp.y > maxY) maxY = sp.y;
				projected++;
			}
		}

		if (projected < 2) continue;
		float boxW = maxX - minX;
		float boxH = maxY - minY;
		if (boxW < 2.f || boxH < 2.f || boxW > maxBoxW || boxH > maxBoxH) continue;
		if (maxX < 0.f || maxY < 0.f || minX > screenSize.x || minY > screenSize.y) continue;

		if (minX < 0.f) minX = 0.f;
		if (minY < 0.f) minY = 0.f;
		if (maxX > screenSize.x) maxX = screenSize.x;
		if (maxY > screenSize.y) maxY = screenSize.y;

		Vec4<float> rect(minX, minY, maxX, maxY);
		D2D::fillRectangle(rect, UIColor(color.r, color.g, color.b, alpha));
		D2D::drawRectangle(rect, UIColor(color.r, color.g, color.b, lineAlpha), 1.5f);
	}
}