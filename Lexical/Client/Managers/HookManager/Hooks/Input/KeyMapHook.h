#pragma once
#include "../FuncHook.h"

class KeyMapHook : public FuncHook {
public:
	using func_t = __int64(__fastcall*)(void*, int);
	static inline func_t oFunc = nullptr;
	static inline func_t oKeyUpFunc = nullptr;
	static inline void* keyboardInstance = nullptr;

private:
	static __int64 KeyInputCallback(void* thisPtr, int key) {
		if (thisPtr != nullptr) {
			keyboardInstance = thisPtr;
		}
		if (key >= 0 && key < 256) {
			Game::setKeyState(static_cast<uint32_t>(key), true);
		}

		static ClickGUI* clickGuiMod = ModuleManager::getModule<ClickGUI>();
		if (clickGuiMod != nullptr && clickGuiMod->isEnabled()) {
			clickGuiMod->onKeyUpdate(key, true);
			return 0;
		}
		if (clickGuiMod != nullptr && key == clickGuiMod->getKeybind()) {
			clickGuiMod->onKeyUpdate(key, true);
			return 0;
		}

		if (Game::canUseMoveKeys()) {
			ModuleManager::onKeyUpdate(key, true);
		}

		if (oFunc != nullptr) {
			return oFunc(thisPtr, key);
		}
		return 0;
	}
public:
	static void createKeyPress(uint64_t key, bool down) {
		if (key < 256) {
			Game::setKeyState(static_cast<uint32_t>(key), down);
		}
		if (keyboardInstance == nullptr) {
			return;
		}
		if (down) {
			if (oFunc != nullptr) {
				oFunc(keyboardInstance, static_cast<int>(key));
			}
		}
		else {
			if (oKeyUpFunc != nullptr) {
				oKeyUpFunc(keyboardInstance, static_cast<int>(key));
			}
		}
	}

	KeyMapHook() {
		OriginFunc = (void*)&oFunc;
		func = (void*)&KeyInputCallback;
	}

	void onHookRequest() override {
		Game::keyMapPtr = nullptr;
	}
};

class KeyUpHook : public FuncHook {
private:
	static __int64 KeyUpCallback(void* thisPtr, int key) {
		if (thisPtr != nullptr) {
			KeyMapHook::keyboardInstance = thisPtr;
		}
		if (key >= 0 && key < 256) {
			Game::setKeyState(static_cast<uint32_t>(key), false);
		}

		static ClickGUI* clickGuiMod = ModuleManager::getModule<ClickGUI>();
		if (clickGuiMod != nullptr && clickGuiMod->isEnabled()) {
			clickGuiMod->onKeyUpdate(key, false);
			return 0;
		}

		if (Game::canUseMoveKeys()) {
			ModuleManager::onKeyUpdate(key, false);
		}

		if (KeyMapHook::oKeyUpFunc != nullptr) {
			return KeyMapHook::oKeyUpFunc(thisPtr, key);
		}
		return 0;
	}
public:
	KeyUpHook() {
		OriginFunc = (void*)&KeyMapHook::oKeyUpFunc;
		func = (void*)&KeyUpCallback;
	}

	void onHookRequest() override {
	}
};