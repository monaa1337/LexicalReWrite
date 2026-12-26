#pragma once
#include "../FuncHook.h"
#include "../DirectX/PresentHook.h"
#include "../../../../../Renderer/MCR.h"
#include "../../../../../Utils/TimerUtil.h"

class SetUpAndRenderHook : public FuncHook {
private:
	using func_t = void(__thiscall*)(ScreenView*, MinecraftUIRenderContext*);
	static inline func_t oFunc;

	static bool tryReadRootName(ScreenView* view, char* outBuf, size_t outBufSize) {
		if (!view || !outBuf || outBufSize == 0)
			return false;
		__try {
			uintptr_t* visualTree = *reinterpret_cast<uintptr_t**>(reinterpret_cast<uintptr_t>(view) + 0x48);
			if (!visualTree)
				return false;
			auto* raw = reinterpret_cast<const uint8_t*>(visualTree) + 0x28;
			size_t len = *reinterpret_cast<const size_t*>(raw + 16);
			size_t cap = *reinterpret_cast<const size_t*>(raw + 24);
			if (len == 0 || len >= outBufSize || cap < len || cap > 4096)
				return false;
			const char* ptr = (cap >= 16) ? *reinterpret_cast<const char* const*>(raw) : reinterpret_cast<const char*>(raw);
			if (!ptr || reinterpret_cast<uintptr_t>(ptr) < 0x10000)
				return false;
			memcpy(outBuf, ptr, len);
			outBuf[len] = '\0';
			return true;
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			return false;
		}
	}

	static void ScreenView_SetUpAndRenderCallback(ScreenView* _this, MinecraftUIRenderContext* renderCtx) {
		if (renderCtx != nullptr && renderCtx->clientInstance != nullptr) {
			Game::clientInstance = renderCtx->clientInstance;
			if (Client::isInitialized()) {
				Client::flushChatQueue();
			}
		}

		oFunc(_this, renderCtx);

		char rootControlName[128]{};
		if (!tryReadRootName(_this, rootControlName, sizeof(rootControlName)))
			return;

		if (strcmp(rootControlName, "debug_screen.debug_screen") == 0) {
			MCR::onRenderScreen(renderCtx);
			MCR::deltaTime = _this->deltaTime;
		}
	}
public:
	SetUpAndRenderHook() {
		OriginFunc = (void*)&oFunc;
		func = (void*)&ScreenView_SetUpAndRenderCallback;
	}
};
