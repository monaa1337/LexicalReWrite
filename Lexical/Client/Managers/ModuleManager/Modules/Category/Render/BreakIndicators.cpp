#include "BreakIndicators.h"
#include "../../../../../../Renderer/MCR.h"
#include "../../../../../../Renderer/D2D.h"

static bool tryReadBreakProgress(LocalPlayer* lp, BlockPos& outPos, float& outProgress) {
	if (!lp || reinterpret_cast<uintptr_t>(lp) < 0x10000)
		return false;
	__try {
		GameMode* gm = lp->gameMode;
		if (!gm || reinterpret_cast<uintptr_t>(gm) < 0x10000)
			return false;
		float prog = gm->destroyProgress;
		if (prog <= 0.f || prog > 1.f)
			return false;
		outProgress = prog;
		outPos = gm->lastBreakPos;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

BreakIndicators::BreakIndicators() : Module("BreakIndicators", "Renders the progress of a block being broken", Category::RENDER) {
	registerSetting(new ColorSetting("StartColor", "The color for the non-broken block", &startColor, UIColor(255, 0, 0), false));
	registerSetting(new ColorSetting("EndColor", "The color for the non-broken block", &endColor, UIColor(0, 255, 0), false));
	registerSetting(new SliderSetting<int>("Alpha", "NULL", &alpha, 40, 0, 255));
	registerSetting(new SliderSetting<int>("LineAlpha", "NULL", &lineAlpha, 175, 0, 255));
}

void BreakIndicators::onLevelRender() {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (localPlayer == nullptr || Game::clientInstance == nullptr)
		return;

	BlockSource* region = Game::clientInstance->getRegion();
	if (region == nullptr)
		return;

	GameMode* gameMode = localPlayer->gameMode;
	if (gameMode == nullptr)
		return;

	float destroyProgress = gameMode->destroyProgress;
	if (destroyProgress > 0.f) {
		BlockPos blockLookingAt = gameMode->lastBreakPos;
		Block* block = region->getBlock(blockLookingAt);
		if (block == nullptr || block->blockLegacy == nullptr)
			return;
		AABB blockAABB;
		block->blockLegacy->getOutline(block, region, &blockLookingAt, &blockAABB);

		UIColor fillColor = ColorUtil::lerp(startColor, endColor, destroyProgress);
		UIColor lineColor = fillColor;

		fillColor.a = alpha;
		lineColor.a = lineAlpha;

		MCR::drawBox3dFilled(blockAABB, fillColor, lineColor, destroyProgress);
	}
}

void BreakIndicators::onD2DRender() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	BlockPos bp{};
	float progress = 0.f;
	if (!tryReadBreakProgress(lp, bp, progress))
		return;
	float half = 0.5f * progress;
	float cx = (float)bp.x + 0.5f;
	float cy = (float)bp.y + 0.5f;
	float cz = (float)bp.z + 0.5f;
	Vec3<float> p[8] = {
		{ cx - half, cy - half, cz - half },
		{ cx + half, cy - half, cz - half },
		{ cx + half, cy - half, cz + half },
		{ cx - half, cy - half, cz + half },
		{ cx - half, cy + half, cz - half },
		{ cx + half, cy + half, cz - half },
		{ cx + half, cy + half, cz + half },
		{ cx - half, cy + half, cz + half }
	};
	Vec2<float> s[8];
	bool ok[8];
	for (int i = 0; i < 8; i++)
		ok[i] = MCR::projectPoint(p[i], s[i]);
	UIColor lineColor = ColorUtil::lerp(startColor, endColor, progress);
	lineColor.a = lineAlpha;
	static const int edges[12][2] = {
		{0,1},{1,2},{2,3},{3,0},
		{4,5},{5,6},{6,7},{7,4},
		{0,4},{1,5},{2,6},{3,7}
	};
	for (int i = 0; i < 12; i++) {
		int a = edges[i][0], b = edges[i][1];
		if (ok[a] && ok[b])
			D2D::drawLine(s[a], s[b], lineColor, 1.5f);
	}
}