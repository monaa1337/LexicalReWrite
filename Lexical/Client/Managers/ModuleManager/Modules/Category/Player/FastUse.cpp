#include "FastUse.h"

static void safeUseItem(GameMode* gm, ItemStack* item) {
	if (!gm || !item)
		return;
	if (reinterpret_cast<uintptr_t>(gm) < 0x100000000ULL)
		return;
	__try {
		gm->useItem(*item);
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
	}
}

FastUse::FastUse() : Module("FastUse", "Allows you to use items at very high speeds", Category::PLAYER) {
	registerSetting(new SliderSetting<int>("Delay", "NULL", &delay, 1, 0, 20));
	registerSetting(new SliderSetting<int>("UsePerTick", "How many time to use each tick", &usePerTick, 1, 1, 64));
	registerSetting(new BoolSetting("OnlyXP", "Only fast use for xp bottle", &onlyXP, false));
}

void FastUse::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	onNormalTick(lp);
}

void FastUse::onNormalTick(LocalPlayer* localPlayer) {
	if (!localPlayer || !localPlayer->gameMode || !Game::canUseMoveKeys())
		return;
	if (!Game::isRightClickDown())
		return;

	ItemStack* carriedItem = localPlayer->getCarriedItem();
	if (!carriedItem || !carriedItem->isValid())
		return;
	Item* item = carriedItem->item.get();
	if (!item || !item->isThrowable())
		return;
	if (onlyXP && item->itemId != 524)
		return;

	if (tickDelay >= delay) {
		for (int i = 0; i < usePerTick; i++)
			safeUseItem(localPlayer->gameMode, carriedItem);
		tickDelay = 0;
	}
	else {
		tickDelay++;
	}
}
