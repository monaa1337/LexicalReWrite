#pragma once
#include "../FuncHook.h"
#include "../../../../../Renderer/D2D.h"
#include "../../../../Client.h"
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

			if (initDeltaTime)
				D2D::deltaTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastTime).count() / 1000.0f;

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

	static void flipCallback(void* rendererCtx) {
		if (Client::isInitialized() && rendererCtx != nullptr) {
			static bool initDeltaTime = false;
			static std::chrono::steady_clock::time_point lastTime;
			static std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();

			currentTime = std::chrono::steady_clock::now();
			if (initDeltaTime)
				D2D::deltaTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastTime).count() / 1000.0f;
			lastTime = currentTime;
			initDeltaTime = true;

			uintptr_t ctx = reinterpret_cast<uintptr_t>(rendererCtx);
			auto* swapChain = *reinterpret_cast<IDXGISwapChain3**>(ctx + 0x2D8);
			auto* d3d12Device = *reinterpret_cast<ID3D12Device**>(ctx + 0x400);
			auto* cmdQueue = *reinterpret_cast<ID3D12CommandQueue**>(ctx + 0xCC9268);

			static HWND window = FindWindowA(nullptr, "Minecraft");
			float dpi = window ? (float)GetDpiForWindow(window) : 96.f;

			if (swapChain && d3d12Device && cmdQueue) {
				D2D::NewFrameD3D12(swapChain, d3d12Device, cmdQueue, dpi);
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
