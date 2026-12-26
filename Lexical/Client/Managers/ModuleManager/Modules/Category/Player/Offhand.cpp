#include "Offhand.h"
#include "../../../../../../Utils/Logger.h"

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

	ItemStack* offhand = localPlayer->getOffhandSlot();
	if (!offhand || offhand->item.get() != nullptr)
		return;

	uint16_t ItemID = (itemMode == 0) ? 584 : 362;

	Container* inventory = localPlayer->playerInventory->container;
	for (int i = 0; i < 36; i++) {
		ItemStack* itemStack = inventory->getItem(i);
		if (!itemStack)
			continue;
		Item* item = itemStack->item.get();
		if (item != nullptr && item->itemId == ItemID) {
			localPlayer->setOffhandSlot(itemStack);
			inventory->removeItem(i, 1);
			break;
		}
	}
}