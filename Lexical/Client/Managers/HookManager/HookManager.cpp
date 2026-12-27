#include "HookManager.h"

#include "Hooks/Game/ClientInstanceUpdateHook.h"
#include "Hooks/Game/SendChatMessageHook.h"
#include "Hooks/Input/KeyMapHook.h"
#include "Hooks/Input/KeyMouseHook.h"
#include "Hooks/Input/CursorHook.h"
#include "Hooks/Render/GetCameraComponentHook.h"
#include "Hooks/Render/GetFovHook.h"
#include "Hooks/Render/GetGammaHook.h"
#include "Hooks/Render/GetViewPerspectiveHook.h"
#include "Hooks/Render/HurtCamHook.h"
#include "Hooks/Render/RenderHitSelectHook.h"
#include "Hooks/Render/RenderLevelHook.h"
#include "Hooks/Render/SetUpAndRenderHook.h"
#include "Hooks/Network/SendPacketHook.h"
#include "Hooks/World/Block/GetBlockHook.h"
#include "Hooks/World/Entity/ActorLerpMotionHook.h"
#include "Hooks/World/Entity/ActorNormalTickHook.h"
#include "Hooks/World/Entity/ActorIsOnFireHook.h"
#include "Hooks/World/Entity/ActorSwingHook.h"
#include "Hooks/World/Entity/ActorSetRotHook.h"
#include "Hooks/World/Entity/MobSwingDurationHook.h"
#include "Hooks/World/Entity/PlayerSlowDownHook.h"
#include "Hooks/World/GameMode/StartDestroyBlockHook.h"
#include "Hooks/World/GameMode/StopDestroyBlockHook.h"
#include "Hooks/World/GameMode/GetPickRangeHook.h"
#include "Hooks/World/Level/LevelTickHook.h"
#include "Hooks/DirectX/PresentHook.h"
#include "Hooks/DirectX/ResizeBuffersHook.h"
#include "../../../SDK/Offsets.hpp"
#include "../../../SDK/Signatures.hpp"

#include <kiero.h>

void HookManager::init() {
	MH_Initialize();

	RequestHook<SendChatMessageHook>(Addresses::ClientInstanceScreenModel_sendChatMessage);
	RequestHook<KeyMouseHook>(Addresses::KeyMouseFunc);
	RequestHook<CursorLockHook>(Addresses::AppPlatform_lockCursor);
	RequestHook<CursorReleaseHook>(Addresses::AppPlatform_releaseCursor);
	RequestHook<CursorShapeHook>(Addresses::AppPlatform_setCursorShape);
	RequestHook<GetFovHook>(Addresses::LevelRendererPlayer_getFov);
	RequestHook<GetGammaHook>(Addresses::Options_getGamma);
	RequestHook<GetViewPerspectiveHook>(Addresses::Options_getViewPerspective);
	RequestHook<RenderLevelHook>(Addresses::LevelRenderer_renderLevel);
	RequestHook<SetUpAndRenderHook>(Addresses::ScreenView_setUpAndRender);

	{
		uintptr_t** PlayerVTable = (uintptr_t**)Addresses::PlayerVTable;
		RequestHook<ActorSwingHook>(PlayerVTable, Offsets::Actor::vtSwing);
		RequestHook<MobSwingDurationHook>(Signatures::Patterns::Mob_getCurrentSwingDuration);
	}

	if (Addresses::GameModeVTable != 0) {
		uintptr_t** GameModeVTable = (uintptr_t**)Addresses::GameModeVTable;
		RequestHook<GetPickRangeHook>(GameModeVTable, Offsets::GameMode::vtGetPickRange);
	}

	if (Addresses::bgfx_d3d12_flip != 0) {
		// 1.26.70.3: bgfx on D3D12 (no dummy device needed)
		RequestHook<BgfxFlipHook>(Addresses::bgfx_d3d12_flip);
	}
	else if (kiero::init(kiero::RenderType::D3D12) == kiero::Status::Success) {
		uintptr_t** methodsTable = (uintptr_t**)kiero::getMethodsTable();
		RequestHook<PresentHook>(methodsTable, 140);
		RequestHook<ResizeBuffersHook>(methodsTable, 145);
	}
	else if (kiero::init(kiero::RenderType::D3D11) == kiero::Status::Success) {
		uintptr_t** methodsTable = (uintptr_t**)kiero::getMethodsTable();
		RequestHook<PresentHook>(methodsTable, 8);
		RequestHook<ResizeBuffersHook>(methodsTable, 13);
	}
	else {
		return;
	}

	auto* ciHook = getHook<ClientInstanceUpdateHook>();
	if (ciHook) {
		bool ciOk = ciHook->enableHook();
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		printf("[HookManager] enable %s: %s\n", ciHook->name, ciOk ? "OK" : "FAIL");
#endif
		if (ciOk) {
			int waitMs = 0;
			while (Game::clientInstance == nullptr && waitMs < 3000) {
				Sleep(100);
				waitMs += 100;
			}
		}
	}

	for (auto& funcHook : hooksCache) {
		if (funcHook != ciHook) {
			bool ok = funcHook->enableHook();
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
			printf("[HookManager] enable %s: %s\n", funcHook->name, ok ? "OK" : "FAIL");
#endif
		}
	}

	// We don't this anymore so we can delete it
	for (auto& funcHook : hooksCache) {
		delete funcHook;
	}
	hooksCache.clear();
}

void HookManager::shutdown() {
	MH_DisableHook(MH_ALL_HOOKS);
	MH_RemoveHook(MH_ALL_HOOKS);
	MH_Uninitialize();
	kiero::shutdown();

	for (auto& funcHook : hooksCache) {
		delete funcHook;
	}
	hooksCache.clear();
}