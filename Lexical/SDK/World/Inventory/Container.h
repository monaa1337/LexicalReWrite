#pragma once
#include "../Item/ItemStack.h"

class Container {
public:
	ItemStack* getItem(int slot) {
		return MemoryUtil::CallVFunc<7, ItemStack*, int>(this, slot);
	}

	void setItem(int slot, ItemStack* item) {
		MemoryUtil::CallVFunc<12, void, int, ItemStack*>(this, slot, item);
	}

	void removeItem(int slot, int count) {
		MemoryUtil::CallVFunc<14, void, int, int>(this, slot, count);
	}

	int getContainerSize() {
		return MemoryUtil::CallVFunc<20, int>(this);
	}

	void swapSlots(int from, int to) {
		MemoryUtil::CallVFunc<45, void, int, int>(this, from, to);
	}
};