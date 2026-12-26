#include "FastEat.h"

FastEat::FastEat() : Module("FastEat", "Eat food faster.", Category::PLAYER) {
	registerSetting(new SliderSetting<int>("Duration", "NULL", &duration, 32, 1, 32));
}

void FastEat::onDisable() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp || !lp->getplayerInventory() || !lp->getplayerInventory()->container) return;
	Container* inv = lp->getplayerInventory()->container;
	for (int i = 0; i < 36; i++) {
		ItemStack* stack = inv->getItem(i);
		if (stack && stack->item) {
			if (stack->item->isFood()) {
				stack->item->setMaxUseDuration(32);
			}
		}
	}
}

void FastEat::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp) return;
	onNormalTick(lp);
}

void FastEat::onNormalTick(LocalPlayer* actor) {
	if (!actor || !actor->getplayerInventory() || !actor->getplayerInventory()->container) return;
	Container* inv = actor->getplayerInventory()->container;
	for (int i = 0; i < 36; i++) {
		ItemStack* stack = inv->getItem(i);
		if (stack && stack->item) {
			if (stack->item->isFood()) {
				stack->item->setMaxUseDuration(duration);
			}
		}
	}
}