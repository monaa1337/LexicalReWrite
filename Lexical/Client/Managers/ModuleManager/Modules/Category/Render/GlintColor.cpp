#include "GlintColor.h"
#include "../../../../../../SDK/Signatures.hpp"

GlintColor::GlintColor() : Module("GlintColor", "NULL", Category::RENDER) {
	registerSetting(new ColorSetting("Color", "NULL", &color, color));
	uintptr_t movssGlintColor = Signatures::scanPattern(Signatures::Patterns::GlintColorMul);
	if (movssGlintColor != 0) {
		glintColorPtr = (mce::Color*)(movssGlintColor + 7 + *(int*)(movssGlintColor + 3));
		DWORD oldProtect = 0;
		VirtualProtect(glintColorPtr, sizeof(mce::Color), PAGE_READWRITE, &oldProtect);
	}
	else {
		glintColorPtr = nullptr;
	}
}

void GlintColor::onDisable() {
	if (glintColorPtr != nullptr)
		*glintColorPtr = mce::Color(0.38f, 0.19f, 0.60799998f, 1.0f);
}

void GlintColor::onClientTick() {
	if (glintColorPtr != nullptr)
		*glintColorPtr = color.toMCColor();
}