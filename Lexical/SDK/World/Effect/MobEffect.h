#pragma once
#include "../../../Utils/MemoryUtil.h"
#include "../../Core/mce.h"

class MobEffect {
public:
	CLASS_MEMBER(mce::Color, color, 0x10);
public:
	static MobEffect* getById(uint32_t id) {
		if (id > 0x24)
			return nullptr;

		MobEffect** effectList = reinterpret_cast<MobEffect**>(Addresses::MobEffectListPtr);
		if (!effectList)
			return nullptr;
		return effectList[id];
	}
};