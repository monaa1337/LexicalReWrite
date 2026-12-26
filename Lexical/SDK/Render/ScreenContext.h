#pragma once
#include "../../Utils/MemoryUtil.h"
#include "../Offsets.hpp"
#include "ShaderColor.h"
#include "Tessellator.h"

class ScreenContext {
public:
	CLASS_MEMBER(mce::Camera*, camera, Offsets::ScreenContext::camera);
	CLASS_MEMBER(ShaderColor*, currentShaderColor, Offsets::ScreenContext::currentShaderColor);
	CLASS_MEMBER(Tessellator*, tessellator, Offsets::ScreenContext::tessellator);
};