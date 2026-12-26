#include "ChunkBorders.h"
#include "../../../../../../Renderer/MCR.h"
#include "../../../../../../Renderer/D2D.h"
#include <cmath>

ChunkBorders::ChunkBorders() : Module("ChunkBorders", "Show chunk borders", Category::RENDER) {
}

void ChunkBorders::onDisable() {
	if (showChunkBorderBoolPtr != nullptr) {
		*showChunkBorderBoolPtr = false;
	}
}

void ChunkBorders::onClientTick() {
	if (showChunkBorderBoolPtr != nullptr) {
		*showChunkBorderBoolPtr = true;
	}
}

static void drawWorldLine(const Vec3<float>& a, const Vec3<float>& b, const UIColor& c, float thickness) {
	Vec2<float> sa, sb;
	if (MCR::projectPoint(a, sa) && MCR::projectPoint(b, sb)) {
		D2D::drawLine(sa, sb, c, thickness);
	}
}

void ChunkBorders::onD2DRender() {
	if (showChunkBorderBoolPtr != nullptr)
		return;
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	Vec3<float> pos = lp->getPos();
	if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(pos.z))
		return;

	float cx = std::floor(pos.x / 16.f) * 16.f;
	float cz = std::floor(pos.z / 16.f) * 16.f;
	float minY = pos.y - 4.f;
	float maxY = pos.y + 8.f;
	UIColor colCorner(255, 220, 40, 220);
	UIColor colLine(80, 180, 255, 180);

	Vec3<float> c0(cx, minY, cz);
	Vec3<float> c1(cx + 16.f, minY, cz);
	Vec3<float> c2(cx + 16.f, minY, cz + 16.f);
	Vec3<float> c3(cx, minY, cz + 16.f);
	Vec3<float> t0(cx, maxY, cz);
	Vec3<float> t1(cx + 16.f, maxY, cz);
	Vec3<float> t2(cx + 16.f, maxY, cz + 16.f);
	Vec3<float> t3(cx, maxY, cz + 16.f);

	drawWorldLine(c0, t0, colCorner, 1.5f);
	drawWorldLine(c1, t1, colCorner, 1.5f);
	drawWorldLine(c2, t2, colCorner, 1.5f);
	drawWorldLine(c3, t3, colCorner, 1.5f);
	drawWorldLine(c0, c1, colLine, 1.f);
	drawWorldLine(c1, c2, colLine, 1.f);
	drawWorldLine(c2, c3, colLine, 1.f);
	drawWorldLine(c3, c0, colLine, 1.f);
	drawWorldLine(t0, t1, colLine, 1.f);
	drawWorldLine(t1, t2, colLine, 1.f);
	drawWorldLine(t2, t3, colLine, 1.f);
	drawWorldLine(t3, t0, colLine, 1.f);
}