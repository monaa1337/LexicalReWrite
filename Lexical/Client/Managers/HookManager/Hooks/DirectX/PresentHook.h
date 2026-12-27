#pragma once
#include "../FuncHook.h"
#include "../../../../../Renderer/D2D.h"
#include "../../../../Client.h"
#include "../../../../../Utils/Logger.h"
#include "../../../../../SDK/Offsets.hpp"
#include <Windows.h>

class PresentHook : public FuncHook {
private:
	using present_t = HRESULT(__thiscall*)(IDXGISwapChain3*, UINT, UINT);
	static inline present_t oPresent;

	static HRESULT presentCallback(IDXGISwapChain3* swapChain, UINT syncInterval, UINT flags) {

		if (!Client::isInitialized())
			return oPresent(swapChain, syncInterval, flags);

		// Initial and Update DeltaTime
		{
			static bool initDeltaTime = false;
			static std::chrono::steady_clock::time_point lastTime;
			static std::chrono::steady_clock::time_point currentTime;

			currentTime = std::chrono::steady_clock::now();

			if (initDeltaTime) {
				float dt = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastTime).count() / 1000.0f;
				D2D::deltaTime = (dt > 0.0f && dt < 0.25f) ? dt : 0.016f;
			}
			else {
				D2D::deltaTime = 0.016f;
			}

			lastTime = currentTime;
			initDeltaTime = true;
		}

		static HWND window = (HWND)FindWindowA(nullptr, (LPCSTR)"Minecraft");

		ID3D12Device* d3d12Device = nullptr;
		ID3D11Device* d3d11Device = nullptr;

		if (SUCCEEDED(swapChain->GetDevice(IID_PPV_ARGS(&d3d12Device)))) {
			// 1.26.70.3: do NOT call RemoveDevice() on D3D12 (game uses bgfx on D3D12)
			d3d12Device->Release();
			return oPresent(swapChain, syncInterval, flags);
		}
		else if (SUCCEEDED(swapChain->GetDevice(IID_PPV_ARGS(&d3d11Device)))) {

			D2D::NewFrame(swapChain, d3d11Device, (float)GetDpiForWindow(window));
			D2D::Render();
			D2D::EndFrame();

			d3d11Device->Release();
		}

		return oPresent(swapChain, syncInterval, flags);
	}
public:
	PresentHook() {
		OriginFunc = (void*)&oPresent;
		func = (void*)&presentCallback;
	}
};

// 1.26.70.3 bgfx::d3d12::flip hook (RendererContextD3D12 vtable[6], RVA 0xCB63380)
class BgfxFlipHook : public FuncHook {
private:
	using flip_t = void(__thiscall*)(void*);
	static inline flip_t oFlip;

	static bool readBgfxPointers(void* rendererCtx, IDXGISwapChain3*& swapChain, ID3D12Device*& d3d12Device, ID3D12CommandQueue*& cmdQueue) {
		__try {
			uintptr_t ctx = reinterpret_cast<uintptr_t>(rendererCtx);
			swapChain = *reinterpret_cast<IDXGISwapChain3**>(ctx + Offsets::Bgfx::swapChain);
			d3d12Device = *reinterpret_cast<ID3D12Device**>(ctx + Offsets::Bgfx::d3d12Device);
			cmdQueue = *reinterpret_cast<ID3D12CommandQueue**>(ctx + Offsets::Bgfx::cmdQueue);
			return true;
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			swapChain = nullptr;
			d3d12Device = nullptr;
			cmdQueue = nullptr;
			return false;
		}
	}

	static void flipCallback(void* rendererCtx) {
		if (Client::isInitialized() && rendererCtx != nullptr) {
			static bool initDeltaTime = false;
			static std::chrono::steady_clock::time_point lastTime;
			static std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();

			currentTime = std::chrono::steady_clock::now();
			if (initDeltaTime) {
				float dt = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastTime).count() / 1000.0f;
				D2D::deltaTime = (dt > 0.0f && dt < 0.25f) ? dt : 0.016f;
			}
			else {
				D2D::deltaTime = 0.016f;
			}
			lastTime = currentTime;
			initDeltaTime = true;

			IDXGISwapChain3* swapChain = nullptr;
			ID3D12Device* d3d12Device = nullptr;
			ID3D12CommandQueue* cmdQueue = nullptr;
			bool readOk = readBgfxPointers(rendererCtx, swapChain, d3d12Device, cmdQueue);

#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
			static bool loggedOnce = false;
			if (!loggedOnce) {
				loggedOnce = true;
				logF("[BgfxFlipHook] readOk=%d ctx=%p swapChain=%p d3d12Device=%p cmdQueue=%p",
					readOk ? 1 : 0, rendererCtx, swapChain, d3d12Device, cmdQueue);
			}
#endif

			static HWND window = FindWindowA(nullptr, "Minecraft");
			float dpi = window ? (float)GetDpiForWindow(window) : 96.f;

			if (readOk && swapChain && d3d12Device && cmdQueue) {
				D2D::NewFrameD3D12(swapChain, d3d12Device, cmdQueue, 96.f);
				D2D::Render();
				D2D::EndFrame();
			}
		}

		return oFlip(rendererCtx);
	}
public:
	BgfxFlipHook() {
		OriginFunc = (void*)&oFlip;
		func = (void*)&flipCallback;
	}
};
