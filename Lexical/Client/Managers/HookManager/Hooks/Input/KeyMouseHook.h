#pragma once
#include "../FuncHook.h"

class KeyMouseHook : public FuncHook {
private:
	using func_t = void(__fastcall*)(__int64, __int64, __int64, __int64, __int64, __int64, __int64, __int64, __int64);
	static inline func_t oFunc = nullptr;

	static void mouseInputCallback(__int64 a1, __int64 mouseButton, __int64 isDown, __int64 mouseX, __int64 mouseY, __int64 relativeMovementX, __int64 relativeMovementY, __int64 a8, __int64 a9) {
		if (a1 != 0) {
			Game::keyMousePtr = (void*)(a1 + 0x10);
		}

		char btn = static_cast<char>(mouseButton);
		char down = static_cast<char>(isDown);
		if (btn >= 1 && btn <= 3) {
			Game::setMouseState(static_cast<uint32_t>(btn), down != 0);
		}

		static ClickGUI* clickGuiMod = ModuleManager::getModule<ClickGUI>();
		if (clickGuiMod != nullptr && clickGuiMod->isEnabled() && Game::getLocalPlayer() != nullptr) {
			clickGuiMod->onMouseUpdate(Vec2<float>((float)static_cast<__int16>(mouseX), (float)static_cast<__int16>(mouseY)), btn, down);
			return;
		}
		if (oFunc != nullptr) {
			oFunc(a1, mouseButton, isDown, mouseX, mouseY, relativeMovementX, relativeMovementY, a8, a9); // raw fwd
		}
	}
public:
	KeyMouseHook() {
		OriginFunc = (void*)&oFunc;
		func = (void*)&mouseInputCallback;
	}
};