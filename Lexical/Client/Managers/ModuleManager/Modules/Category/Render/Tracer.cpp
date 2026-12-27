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
	Vec2<float> windowSize = D2D::getWindowSize();
	if (windowSize.x <= 0.f || windowSize.y <= 0.f)
		return;

	Vec3<float> camOrigin = MCR::getFrameOrigin();
	Vec3<float> camForward = MCR::getFrameForward();
	Vec3<float> startWorld(
		camOrigin.x + camForward.x * 0.15f,
		camOrigin.y + camForward.y * 0.15f,
		camOrigin.z + camForward.z * 0.15f
	);

	size_t count = 0;
	const MCR::CachedEntity* entities = MCR::getFrameEntities(count);
	for (size_t idx = 0; idx < count; ++idx) {
		const MCR::CachedEntity& ent = entities[idx];
		if (ent.isLocal) continue;
		if (!mobs && (!ent.isPlayer || ent.nameLen == 0)) continue;
		if (ent.distSq > 16384.f) continue;

		Vec3<float> targetWorld(
			(ent.box.lower.x + ent.box.upper.x) * 0.5f,
			(ent.box.lower.y + ent.box.upper.y) * 0.5f,
			(ent.box.lower.z + ent.box.upper.z) * 0.5f
		);
		Vec2<float> screenStart;
		Vec2<float> screenEnd;
		if (MCR::projectSegment3D(startWorld, targetWorld, screenStart, screenEnd)) {
			D2D::drawLine(screenStart, screenEnd, color, 1.25f);
		}
	}
}