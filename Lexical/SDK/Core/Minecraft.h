#pragma once
#include <cstdint>
#include "../Offsets.hpp"

class Minecraft {
public:
	float* getSimTimer() const {
		return *reinterpret_cast<float* const*>(reinterpret_cast<uintptr_t>(this) + Offsets::Minecraft::simTimer);
	}
	float* getRenderTimer() const {
		return *reinterpret_cast<float* const*>(reinterpret_cast<uintptr_t>(this) + Offsets::Minecraft::renderTimer);
	}
};
