#include "FastEat.h"

static void trySetFoodDuration(Container* inv, int slot, int duration) {
	if (!inv)
		return;
	__try {
		ItemStack* stack = inv->getItem(slot);
		if (!stack || reinterpret_cast<uintptr_t>(stack) < 0x100000000ULL)
			return;
		Item* item = stack->item.get();
		if (!item || reinterpret_cast<uintptr_t>(item) < 0x100000000ULL)
			return;
		if (item->isFood())
			item->setMaxUseDuration(duration);
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
	}
}

FastEat::FastEat() : Module("FastEat", "Eat food faster.", Category::PLAYER) {
	registerSetting(new SliderSetting<int>("Duration", "NULL", &duration, 32, 1, 32));
}

void FastEat::onDisable() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp || !lp->playerInventory || !lp->playerInventory->container)
		return;
	Container* inv = lp->playerInventory->container;
	for (int i = 0; i < 36; i++)
		trySetFoodDuration(inv, i, 32);
}

void FastEat::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	onNormalTick(lp);
}

void FastEat::onNormalTick(LocalPlayer* actor) {
	if (!actor || !actor->playerInventory || !actor->playerInventory->container)
		return;
	Container* inv = actor->playerInventory->container;
	for (int i = 0; i < 36; i++)
		trySetFoodDuration(inv, i, duration);
}
