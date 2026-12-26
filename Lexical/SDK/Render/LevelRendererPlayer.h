#pragma once
#include "../../Utils/MemoryUtil.h"
#include "../Offsets.hpp"

class LevelRendererPlayer {
public:
	CLASS_MEMBER(Vec3<float>, Origin, Offsets::LevelRendererPlayer::origin);
	CLASS_MEMBER(Vec3<float>, realOrigin, Offsets::LevelRendererPlayer::realOrigin);
	CLASS_MEMBER(float, fovX, Offsets::LevelRendererPlayer::fovX);
	CLASS_MEMBER(float, fovY, Offsets::LevelRendererPlayer::fovY);
};