#pragma once
#include "../Item/ItemStack.h"
#include "../../Offsets.hpp"

class Container {
public:
	ItemStack* getItem(int slot) {
		return MemoryUtil::CallVFunc<Offsets::Container::vtGetItem, ItemStack*, int>(this, slot);
	}

	void setItem(int slot, ItemStack* item) {
		MemoryUtil::CallVFunc<Offsets::Container::vtSetItem, void, int, ItemStack*>(this, slot, item);
	}

	void removeItem(int slot, int count) {
		MemoryUtil::CallVFunc<Offsets::Container::vtRemoveItem, void, int, int>(this, slot, count);
	}

	int getContainerSize() {
		return MemoryUtil::CallVFunc<Offsets::Container::vtGetContainerSize, int>(this);
	}

	void swapSlots(int from, int to) {
		MemoryUtil::CallVFunc<Offsets::Container::vtSwapSlots, void, int, int>(this, from, to);
	}
};