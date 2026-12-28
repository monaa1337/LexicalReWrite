#pragma once
#include "../Utils/MemoryUtil.h"

#include "Core/ClientInstance.h"
#include "Network/MinecraftPackets.h"
#include "Network/PacketSender.h"
#include "World/Inventory/Transaction/ComplexInventoryTransaction.h"
#include "World/Inventory/Transaction/ItemUseInventoryTransaction.h"
#include "World/Inventory/Transaction/ItemUseOnActorInventoryTransaction.h"
#include "Render/MinecraftUIRenderContext.h"
#include "Render/ScreenView.h"
#include "MCTextFormat.h"

namespace Game {
	extern ClientInstance* clientInstance;
	extern GameMode* liveGameMode;
	inline ClientInstance* getClientInstance() { return clientInstance; }
	extern void* keyMapPtr;
	extern void* keyMousePtr;
	extern bool keys[256];
	extern bool mouseDown[8];
	extern int viewPerspectiveMode;

	void setKeyState(uint32_t key, bool isDown);
	void setMouseState(uint32_t button, bool isDown);
	bool isKeyDown(uint32_t key);
	bool isLeftClickDown();
	bool isRightClickDown();
	void DisplayClientMessage(const char* fmt, ...);

	inline bool canUseMoveKeys() {
		if (!clientInstance || !clientInstance->mcGame)
			return false;
		return clientInstance->mcGame->mouseGrabbed;
	}

	inline LocalPlayer* getLocalPlayer() {
		if (!clientInstance)
			return nullptr;
		return clientInstance->getLocalPlayer();
	}
}
