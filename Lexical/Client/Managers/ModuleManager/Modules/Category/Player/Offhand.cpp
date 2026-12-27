#include "Offhand.h"

static bool trySwapOffhand(LocalPlayer* localPlayer, uint16_t targetItemId) {
	if (!localPlayer || !localPlayer->playerInventory || !localPlayer->playerInventory->container)
		return false;
	__try {
		ActorEquipmentComponent* eq = localPlayer->getActorEquipmentComponent();
		if (!eq || !eq->offhandContainer)
			return false;
		ItemStack* offhand = localPlayer->getOffhandSlot();
		if (!offhand || offhand->item.get() != nullptr)
			return false;
		Container* inventory = localPlayer->playerInventory->container;
		for (int i = 0; i < 36; i++) {
			ItemStack* itemStack = inventory->getItem(i);
			if (!itemStack || reinterpret_cast<uintptr_t>(itemStack) < 0x100000000ULL)
				continue;
			Item* item = itemStack->item.get();
			if (item != nullptr && item->itemId == targetItemId) {
				localPlayer->setOffhandSlot(itemStack);
				inventory->removeItem(i, 1);
				return true;
			}
		}
		return false;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

Offhand::Offhand() : Module("Offhand", "Automatically puts totems/shields into your offhand", Category::PLAYER) {
	itemModeEnum = (EnumSetting*)registerSetting(new EnumSetting("Item", "Item to switch ", { "Totem", "Shield" }, &itemMode, 0));
}

std::string Offhand::getModeText() {
	return itemModeEnum->enumList[itemMode];
}

void Offhand::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	onNormalTick(lp);
}

void Offhand::onNormalTick(LocalPlayer* localPlayer) {
	if (!localPlayer || !localPlayer->playerInventory || !localPlayer->playerInventory->container)
		return;
	uint16_t itemId = (itemMode == 0) ? 584 : 362;
	trySwapOffhand(localPlayer, itemId);
}
