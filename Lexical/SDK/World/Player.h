#pragma once
#include "Mob.h"
#include "GameMode.h"
#include "Inventory/PlayerInventory.h"
#include "Inventory/Transaction/InventoryTransactionManager.h"
#include "Inventory/Transaction/ComplexInventoryTransaction.h"
#include "../Offsets.hpp"

class Player : public Mob {
public:
	CLASS_MEMBER(PlayerInventory*, playerInventory, Offsets::Player::supplies);
	CLASS_MEMBER(GameMode*, gameMode, Offsets::Player::gameMode);
public:
	InventoryTransactionManager* getTransactionManager() {
		return reinterpret_cast<InventoryTransactionManager*>((uintptr_t)(this) + Offsets::Player::transactionManager);
	}
	void playEmote(std::string const& sex, bool t) {
		return MemoryUtil::CallVFunc<Offsets::Player::vtPlayEmote, void, std::string const&, bool>(this, sex, t);
	}
	void setSprinting(bool shouldSprint) {
		MemoryUtil::CallVFunc<Offsets::Player::vtSetSprinting, void, bool>(this, shouldSprint);
	}
	int getItemUseDuration() {
		return MemoryUtil::CallVFunc<Offsets::Player::vtGetItemUseDuration, int>(this);
	}
};
