#pragma once
#include "../FuncHook.h"

class CursorReleaseHook : public FuncHook {
public:
	using func_t = void(__fastcall*)(void*);
	static inline func_t oFunc = nullptr;
	static inline void* appPlatform = nullptr;
	static inline bool isLocked = false;

private:
	static void releaseCursorCallback(void* thisPtr) {
		appPlatform = thisPtr;
		isLocked = false;
		if (oFunc != nullptr) {
			oFunc(thisPtr);
		}
	}
public:
	CursorReleaseHook() {
		OriginFunc = (void*)&oFunc;
		func = (void*)&releaseCursorCallback;
	}
};

class CursorLockHook : public FuncHook {
public:
	using func_t = void(__fastcall*)(void*);
	static inline func_t oFunc = nullptr;

	static void forceRelease() {
		if (CursorReleaseHook::appPlatform != nullptr && CursorReleaseHook::oFunc != nullptr) {
			CursorReleaseHook::isLocked = false;
			CursorReleaseHook::oFunc(CursorReleaseHook::appPlatform);
		}
	}

	static void forceLock() {
		if (CursorReleaseHook::appPlatform != nullptr && oFunc != nullptr) {
			CursorReleaseHook::isLocked = true;
			oFunc(CursorReleaseHook::appPlatform);
		}
	}

private:
	static void lockCursorCallback(void* thisPtr) {
		CursorReleaseHook::appPlatform = thisPtr;
		static ClickGUI* clickGuiMod = ModuleManager::getModule<ClickGUI>();
		if (clickGuiMod != nullptr && clickGuiMod->isEnabled() && Game::getLocalPlayer() != nullptr) {
			return;
		}
		CursorReleaseHook::isLocked = true;
		if (oFunc != nullptr) {
			oFunc(thisPtr);
		}
	}
public:
	CursorLockHook() {
		OriginFunc = (void*)&oFunc;
		func = (void*)&lockCursorCallback;
	}
};

class CursorShapeHook : public FuncHook {
public:
	using func_t = void(__fastcall*)(void*, int);
	static inline func_t oFunc = nullptr;

	static void forceArrow() {
		if (CursorReleaseHook::appPlatform != nullptr && oFunc != nullptr) {
			oFunc(CursorReleaseHook::appPlatform, 0); // IDC_ARROW
		}
	}

private:
	static void setCursorShapeCallback(void* thisPtr, int cursorType) {
		CursorReleaseHook::appPlatform = thisPtr;
		static ClickGUI* clickGuiMod = ModuleManager::getModule<ClickGUI>();
		if (clickGuiMod != nullptr && clickGuiMod->isEnabled() && Game::getLocalPlayer() != nullptr) {
			cursorType = 0; // IDC_ARROW
		}
		if (oFunc != nullptr) {
			oFunc(thisPtr, cursorType);
		}
	}
public:
	CursorShapeHook() {
		OriginFunc = (void*)&oFunc;
		func = (void*)&setCursorShapeCallback;
	}
};
