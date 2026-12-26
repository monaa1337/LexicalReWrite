#pragma once
#include "../../Utils/MemoryUtil.h"

class LevelRendererPlayer {
public:
	CLASS_MEMBER(Vec3<float>, Origin, 0x660);
	CLASS_MEMBER(Vec3<float>, realOrigin, 0x660);
	CLASS_MEMBER(float, fovX, 0xF58);
	CLASS_MEMBER(float, fovY, 0xF6C);
};