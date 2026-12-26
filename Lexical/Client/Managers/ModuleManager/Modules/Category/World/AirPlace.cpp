#include "AirPlace.h"
#include "../../../../../../Renderer/MCR.h"
#include "../../../../../../Renderer/D2D.h"

AirPlace::AirPlace() : Module("AirPlace", "Place block on air", Category::WORLD) {
	registerSetting(new BoolSetting("Render", "Renders a block overlay where your block will be placed", &render, true));
	registerSetting(new ColorSetting("Color", "NULL", &color, UIColor(0, 255, 0), false));
	registerSetting(new SliderSetting<int>("Opacity", "NULL", &opacity, 0, 0, 255));
	registerSetting(new SliderSetting<int>("LineOpacity", "NULL", &lineOpacity, 255, 0, 255));
}

void AirPlace::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	onNormalTick(lp);
}

void AirPlace::onNormalTick(LocalPlayer* localPlayer) {
	shouldRender = false;
	if (!localPlayer || !localPlayer->gameMode || !Game::clientInstance)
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

	if (hitResult->type == HitResultType::AIR) {
		ItemStack* carriedItem = localPlayer->getCarriedItem();
		if (carriedItem && carriedItem->isValid() && carriedItem->isBlock()) {

			Vec3<float> endPos = hitResult->endPos;
			BlockPos placePos;
			placePos.x = (int)floorf(endPos.x);
			placePos.y = (int)floorf(endPos.y);
			placePos.z = (int)floorf(endPos.z);

			if (Game::canUseMoveKeys()) {
				if (Game::isRightClickDown()) {
					if (shouldPlace) {
						localPlayer->gameMode->buildBlock(placePos, 0, true);
						shouldPlace = false;
					}
				}
				else {
					shouldPlace = true;
				}
			}

			renderAABB.lower = placePos.CastTo<float>();
			renderAABB.upper = renderAABB.lower.add(Vec3<float>(1.f, 1.f, 1.f));
			shouldRender = true;
		}
	}
}

void AirPlace::onLevelRender() {
	if (!render)
		return;

	if (!shouldRender)
		return;

	MCR::drawBox3dFilled(renderAABB, UIColor(color.r, color.g, color.b, opacity), UIColor(color.r, color.g, color.b, lineOpacity));
}

void AirPlace::onD2DRender() {
	if (!render || !shouldRender)
		return;
	Vec3<float> p[8] = {
		{ renderAABB.lower.x, renderAABB.lower.y, renderAABB.lower.z },
		{ renderAABB.upper.x, renderAABB.lower.y, renderAABB.lower.z },
		{ renderAABB.upper.x, renderAABB.lower.y, renderAABB.upper.z },
		{ renderAABB.lower.x, renderAABB.lower.y, renderAABB.upper.z },
		{ renderAABB.lower.x, renderAABB.upper.y, renderAABB.lower.z },
		{ renderAABB.upper.x, renderAABB.upper.y, renderAABB.lower.z },
		{ renderAABB.upper.x, renderAABB.upper.y, renderAABB.upper.z },
		{ renderAABB.lower.x, renderAABB.upper.y, renderAABB.upper.z }
	};
	Vec2<float> s[8];
	bool ok[8];
	for (int i = 0; i < 8; i++)
		ok[i] = MCR::projectPoint(p[i], s[i]);
	UIColor lineCol(color.r, color.g, color.b, lineOpacity);
	static const int edges[12][2] = {
		{0,1},{1,2},{2,3},{3,0},
		{4,5},{5,6},{6,7},{7,4},
		{0,4},{1,5},{2,6},{3,7}
	};
	for (int i = 0; i < 12; i++) {
		int a = edges[i][0], b = edges[i][1];
		if (ok[a] && ok[b])
			D2D::drawLine(s[a], s[b], lineCol, 1.5f);
	}
}