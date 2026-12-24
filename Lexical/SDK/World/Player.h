#pragma once
#include "Mob.h"
#include "GameMode.h"
#include "Inventory/PlayerInventory.h"
#include "Inventory/Transaction/InventoryTransactionManager.h"
#include "Inventory/Transaction/ComplexInventoryTransaction.h"

class Player : public Mob {
public:
	CLASS_MEMBER(PlayerInventory*, playerInventory, 0x5F8); // 1.26.70.3 (was 0x5E0 / 0x760)
	CLASS_MEMBER(GameMode*, gameMode, 0xEC8);
public:
	InventoryTransactionManager* getTransactionManager() {
		return reinterpret_cast<InventoryTransactionManager*>((uintptr_t)(this) + 0xE98);
	}
	 void playEmote(std::string const& sex, bool t){
		return MemoryUtil::CallVFunc<70, void, std::string const&, bool>(this, sex, t);
	}
	void setSprinting(bool shouldSprint) {
		MemoryUtil::CallVFunc<0x8E, void, bool>(this, shouldSprint);
	}
	int getItemUseDuration() {
		return MemoryUtil::CallVFunc<0x95, int>(this);
	}
};
