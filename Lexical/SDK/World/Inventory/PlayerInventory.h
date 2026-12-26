#pragma once
#include "Container.h"
#include "../../Offsets.hpp"

class PlayerInventory {
public:
	CLASS_MEMBER(int32_t, selectedSlot, Offsets::PlayerInventory::selectedSlot);
	CLASS_MEMBER(Container*, container, Offsets::PlayerInventory::container);
};