#pragma once
#include "../FuncHook.h"

class HurtCamHook : public FuncHook {
private:
	using func_t = __int64(__thiscall*)(Actor*, char, uint32_t);
	static inline func_t oFunc;

	static void clearHurtTime(Actor* a1) {
		__try {
			uint32_t* a4 = *reinterpret_cast<uint32_t**>(reinterpret_cast<uintptr_t>(a1) + 0x5A8); // Mob::hurtTime
			if (a4 != nullptr) {
				*a4 = 0;
			}
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
		}
	}

	static __int64 CauseHurtCamCallback(Actor* a1, char a2, uint32_t a3) {
		if (!oFunc)
			return 0;
		__int64 result = oFunc(a1, a2, a3);

		static NoHurtCam* noHurtCamMod = ModuleManager::getModule<NoHurtCam>();

		if (noHurtCamMod != nullptr && noHurtCamMod->isEnabled() && a2 == 2 && a1 != nullptr && a1 == Game::getLocalPlayer()) {
			clearHurtTime(a1);
		}

		return result;
	}
public:
	HurtCamHook() {
		OriginFunc = (void*)&oFunc;
		func = (void*)&CauseHurtCamCallback;
	}
	// search for "minecraft:totem_particle" lel
};