#include "BlockHighlight.h"
#include "../../../../../../Renderer/MCR.h"
#include "../../../../../../Renderer/D2D.h"

static bool tryReadHitBlock(Level* level, BlockPos& outPos) {
	if (!level || reinterpret_cast<uintptr_t>(level) < 0x10000)
		return false;
	__try {
		HitResult* hr = level->getHitResult();
		if (!hr || reinterpret_cast<uintptr_t>(hr) < 0x10000)
			return false;
		if (hr->type != HitResultType::BLOCK)
			return false;
		outPos = hr->blockPos;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static void drawAabbWireframeD2D(const AABB& aabb, const UIColor& lineColor, float thickness) {
	Vec3<float> p[8] = {
		{ aabb.lower.x, aabb.lower.y, aabb.lower.z },
		{ aabb.upper.x, aabb.lower.y, aabb.lower.z },
		{ aabb.upper.x, aabb.lower.y, aabb.upper.z },
		{ aabb.lower.x, aabb.lower.y, aabb.upper.z },
		{ aabb.lower.x, aabb.upper.y, aabb.lower.z },
		{ aabb.upper.x, aabb.upper.y, aabb.lower.z },
		{ aabb.upper.x, aabb.upper.y, aabb.upper.z },
		{ aabb.lower.x, aabb.upper.y, aabb.upper.z }
	};
	Vec2<float> s[8];
	bool ok[8];
	for (int i = 0; i < 8; i++)
		ok[i] = MCR::projectPoint(p[i], s[i]);
	static const int edges[12][2] = {
		{0,1},{1,2},{2,3},{3,0},
		{4,5},{5,6},{6,7},{7,4},
		{0,4},{1,5},{2,6},{3,7}
	};
	for (int i = 0; i < 12; i++) {
		int a = edges[i][0], b = edges[i][1];
		if (ok[a] && ok[b])
			D2D::drawLine(s[a], s[b], lineColor, thickness);
	}
}

BlockHighlight::BlockHighlight() : Module("BlockHighlight", "Highlights the block that you are currently looking at", Category::RENDER) {
	registerSetting(new ColorSetting("Color", "NULL", &color, UIColor(255, 255, 255), false));
	registerSetting(new SliderSetting<int>("Alpha", "NULL", &alpha, 40, 0, 255));
	registerSetting(new SliderSetting<int>("LineAlpha", "NULL", &lineAlpha, 175, 0, 255));
	registerSetting(new BoolSetting("Slide", "NULL", &slide, false));
	registerSetting(new SliderSetting<float>("SlideSpeed", "NULL", &slideSpeed, 10.f, 5.f, 20.f));
	oldRenderAABB.lower.y = -999.f;
}

void BlockHighlight::onLevelRender() {
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (localPlayer == nullptr || Game::clientInstance == nullptr)
		return;
	BlockSource* region = Game::clientInstance->getRegion();
	if (region == nullptr)
		return;

	Level* level = localPlayer->level;
	if (level == nullptr)
		return;

	HitResult* hitResult = level->getHitResult();
	if (hitResult == nullptr)
		return;

	if (hitResult->type == HitResultType::BLOCK) {
		BlockPos blockLookingAt = hitResult->blockPos;
		Block* block = region->getBlock(blockLookingAt);
		if (block == nullptr || block->blockLegacy == nullptr)
			return;
		AABB blockAABB;
		block->blockLegacy->getOutline(block, region, &blockLookingAt, &blockAABB);

		AABB renderAABB = blockAABB;
		if (slide) {
			if (oldRenderAABB.lower.y == -999.f) {
				oldRenderAABB = renderAABB;
			}
			else {
				float animSpeed = MCR::deltaTime * slideSpeed;
				oldRenderAABB.lower = oldRenderAABB.lower.lerp(blockAABB.lower, animSpeed, animSpeed, animSpeed);
				oldRenderAABB.upper = oldRenderAABB.upper.lerp(blockAABB.upper, animSpeed, animSpeed, animSpeed);
			}
			renderAABB = oldRenderAABB;
		}
		else {
			oldRenderAABB.lower.y = -999.f;
		}
		MCR::drawBox3dFilled(renderAABB, UIColor(color.r, color.g, color.b, alpha), UIColor(color.r, color.g, color.b, lineAlpha));
	}
	else {
		oldRenderAABB.lower.y = -999.f;
	}
}

void BlockHighlight::onD2DRender() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp || !lp->level)
		return;
	BlockPos bp{};
	if (!tryReadHitBlock(lp->level, bp)) {
		oldRenderAABB.lower.y = -999.f;
		return;
	}
	AABB blockAABB;
	blockAABB.lower = Vec3<float>((float)bp.x, (float)bp.y, (float)bp.z);
	blockAABB.upper = Vec3<float>((float)bp.x + 1.f, (float)bp.y + 1.f, (float)bp.z + 1.f);
	AABB renderAABB = blockAABB;
	if (slide) {
		if (oldRenderAABB.lower.y == -999.f) {
			oldRenderAABB = renderAABB;
		}
		else {
			float animSpeed = D2D::deltaTime * slideSpeed;
			if (animSpeed > 1.f) animSpeed = 1.f;
			oldRenderAABB.lower = oldRenderAABB.lower.lerp(blockAABB.lower, animSpeed, animSpeed, animSpeed);
			oldRenderAABB.upper = oldRenderAABB.upper.lerp(blockAABB.upper, animSpeed, animSpeed, animSpeed);
		}
		renderAABB = oldRenderAABB;
	}
	else {
		oldRenderAABB.lower.y = -999.f;
	}
	drawAabbWireframeD2D(renderAABB, UIColor(color.r, color.g, color.b, lineAlpha), 1.5f);
}