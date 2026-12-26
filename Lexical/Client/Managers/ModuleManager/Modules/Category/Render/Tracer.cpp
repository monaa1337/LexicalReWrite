#include "Tracer.h"

Tracer::Tracer() : Module("Tracer", "Draws lines to ESP highlighted entities.", Category::RENDER) {
	registerSetting(new ColorSetting("Color", "NULL", &color, UIColor(255, 255, 255, 175)));
	registerSetting(new BoolSetting("Mobs", "NULL", &mobs, false));
}

static bool safeReadTracerEyePos(Actor* actor, Vec3<float>& outEyePos) {
	if (!actor || reinterpret_cast<uintptr_t>(actor) < 0x10000)
		return false;
	__try {
		outEyePos = actor->getEyePos();
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static bool safeTracerW2S(ClientInstance* ci, const Vec3<float>& worldPos, Vec2<float>& screenPos) {
	if (!ci)
		return false;
	__try {
		return ci->WorldToScreen(worldPos, screenPos);
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

void Tracer::onLevelRender() {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	Tessellator* tessellator = MCR::tessellator;
	if (!localPlayer || !localPlayer->level || !tessellator || !MCR::screenCtx || !MCR::blendMaterial)
		return;
	ActorRotationComponent* rot = localPlayer->getActorRotationComponent();
	if (!rot)
		return;
	ClientInstance* ci = Game::clientInstance;
	if (!ci || !ci->getLevelRenderer() || !ci->getLevelRenderer()->levelRendererPlayer)
		return;

	float calcYaw = (rot->presentRot.y + 90.f) * (PI / 180.f);
	float calcPitch = (rot->presentRot.x) * -(PI / 180.f);
	Vec3<float> moveVec;
	moveVec.x = cos(calcYaw) * cos(calcPitch) * 0.2f;
	moveVec.y = sin(calcPitch) * 0.2f;
	moveVec.z = sin(calcYaw) * cos(calcPitch) * 0.2f;

	Vec3<float> origin = ci->getLevelRenderer()->levelRendererPlayer->realOrigin;

	Vec3<float> start = moveVec;
	MCR::setColor(color);
	for (auto& actor : localPlayer->level->getRuntimeActorList()) {
		if (!actor) continue;
		if (TargetUtil::isTargetValid(actor, mobs)) {
			Vec3<float> endPos;
			if (!safeReadTracerEyePos(actor, endPos)) continue;
			Vec3<float> end = endPos.sub(origin);
			tessellator->begin(VertextFormat::LINE_LIST, 2);
			tessellator->vertex(start.x, start.y, start.z);
			tessellator->vertex(end.x, end.y, end.z);
			MeshHelpers::renderMeshImmediately(MCR::screenCtx, tessellator, MCR::blendMaterial);
		}
	}
}

void Tracer::onD2DRender() {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (!localPlayer || !localPlayer->level)
		return;

	Vec2<float> windowSize = D2D::getWindowSize();
	if (windowSize.x <= 0.f || windowSize.y <= 0.f)
		return;

	Vec2<float> start(windowSize.x * 0.5f, windowSize.y * 0.5f);
	Vec3<float> lpEye;
	if (safeReadTracerEyePos(localPlayer, lpEye)) {
		Vec2<float> lpHeadScreen;
		if (MCR::projectPoint(lpEye.add2(0.f, 0.25f, 0.f), lpHeadScreen)) {
			start = lpHeadScreen;
		}
	}

	const auto& actors = localPlayer->level->getRuntimeActorListRef();
	for (Actor* actor : actors) {
		if (!actor || actor == localPlayer) continue;
		if (!TargetUtil::isTargetValid(actor, mobs, 128.f)) continue;
		Vec3<float> eyePos;
		if (!safeReadTracerEyePos(actor, eyePos)) continue;
		Vec2<float> screenPos;
		if (MCR::projectTracerTarget(eyePos.add2(0.f, 0.2f, 0.f), screenPos)) {
			D2D::drawLine(start, screenPos, color, 1.25f);
		}
	}
}