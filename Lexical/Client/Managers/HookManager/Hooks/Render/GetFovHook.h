#pragma once
#include "../FuncHook.h"

class GetFovHook : public FuncHook {
private:
	using func_t = float(__thiscall*)(LevelRendererPlayer*, float, bool);
	static inline func_t oFunc;

	static float GetFovCallback(LevelRendererPlayer* _this, float a, bool applyEffects) {
		static bool initialized = false;
		static void* getFovForCameraReceive = nullptr;
		if (!initialized) {
			initialized = true;
			getFovForCameraReceive = (void*)MemoryUtil::findSignature("F3 0F 59 05 ?? ?? ?? ?? 48 8B C7 48 8B 5C 24");
		}
		if (getFovForCameraReceive != nullptr && _ReturnAddress() == getFovForCameraReceive) {
			static CustomFov* customFovMod = ModuleManager::getModule<CustomFov>();
			if (customFovMod != nullptr && customFovMod->isEnabled())
				return customFovMod->fov;
		}

		return oFunc ? oFunc(_this, a, applyEffects) : a;
	}
public:
	GetFovHook() {
		OriginFunc = (void*)&oFunc;
		func = (void*)&GetFovCallback;
	}
};