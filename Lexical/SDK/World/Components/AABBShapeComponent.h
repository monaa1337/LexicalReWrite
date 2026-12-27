#pragma once
#include "../../../Utils/Maths.h"

struct AABBShapeComponent {
public:
	AABB aabb;
	__declspec(property(get = getWidth, put = setWidth)) float width;
	__declspec(property(get = getHeight, put = setHeight)) float height;
	float getWidth() const { return aabb.size.x; }
	void setWidth(float v) { aabb.size.x = v; }
	float getHeight() const { return aabb.size.y; }
	void setHeight(float v) { aabb.size.y = v; }
};

static_assert(sizeof(AABBShapeComponent) == 0x20, "AABBShapeComponent must be 32 bytes");
