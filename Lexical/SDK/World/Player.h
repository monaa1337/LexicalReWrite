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
	static GameMode* checkGameModeCandidate(const Player* self, uintptr_t cand) {
		if (!EnttLookup::isReadableRange(cand, 0x10))
			return nullptr;
		__try {
			uintptr_t vt = *reinterpret_cast<uintptr_t*>(cand);
			if (Addresses::GameModeVTable != 0 && vt != Addresses::GameModeVTable)
				return nullptr;
			uintptr_t owner = *reinterpret_cast<uintptr_t*>(cand + Offsets::GameMode::player);
			if (owner != reinterpret_cast<uintptr_t>(self))
				return nullptr;
			return reinterpret_cast<GameMode*>(cand);
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			return nullptr;
		}
	}

	GameMode* resolveGameMode() {
		static ptrdiff_t cachedOffset = static_cast<ptrdiff_t>(Offsets::Player::gameMode);
		uintptr_t self = reinterpret_cast<uintptr_t>(this);
		if (!EnttLookup::isReadableRange(self, 0x1100))
			return nullptr;
		__try {
			uintptr_t direct = *reinterpret_cast<uintptr_t*>(self + cachedOffset);
			if (GameMode* gm = checkGameModeCandidate(this, direct))
				return gm;
			if (Addresses::GameModeVTable != 0) {
				for (ptrdiff_t off = 0xD00; off <= 0x1100; off += 8) {
					uintptr_t cand = *reinterpret_cast<uintptr_t*>(self + off);
					if (GameMode* gm = checkGameModeCandidate(this, cand)) {
						cachedOffset = off;
						return gm;
					}
				}
			}
			return nullptr;
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			return nullptr;
		}
	}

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
