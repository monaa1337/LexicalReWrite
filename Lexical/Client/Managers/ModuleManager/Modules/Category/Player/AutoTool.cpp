#include "AutoTool.h"

AutoTool::AutoTool() : Module("AutoTool", "Automatically switches to the most effective tool when performing an action", Category::PLAYER) {
}

int AutoTool::getBestDestoryItemSlot(Block* block) {
	if (!block || !block->blockLegacy || block->blockLegacy->blockId == 0)
		return -1;

	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (!localPlayer || !localPlayer->playerInventory || !localPlayer->playerInventory->container)
		return -1;
	PlayerInventory* plrInv = localPlayer->playerInventory;
	ItemStack* carried = localPlayer->getCarriedItem();
	if (!carried)
		return -1;

	int bestSlot = plrInv->selectedSlot;
	float cachedSpeed = carried->getDestroySpeed(block);

	for (int i = 0; i < 9; i++) {
		ItemStack* itemStack = plrInv->container->getItem(i);
		if (!itemStack)
			continue;
		float curSpeed = itemStack->getDestroySpeed(block);
		if (curSpeed > cachedSpeed) {
			bestSlot = i;
			cachedSpeed = curSpeed;
		}
	}
	return bestSlot;
}

void AutoTool::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	onNormalTick(lp);
}

void AutoTool::onNormalTick(LocalPlayer* localPlayer) {
	if (!localPlayer || !localPlayer->level || !localPlayer->playerInventory || !Game::clientInstance || !Game::canUseMoveKeys())
		return;

	BlockSource* region = Game::clientInstance->getRegion();
	if (!region)
		return;
	Level* level = localPlayer->level;
	HitResult* hitResult = level->getHitResult();
	if (!hitResult)
		return;

	int32_t& selectedSlot = localPlayer->playerInventory->selectedSlot;

	if (hitResult->type == HitResultType::BLOCK && Game::isLeftClickDown()) {
		Block* blk = region->getBlock(hitResult->blockPos);
		int bestSlot = getBestDestoryItemSlot(blk);
		if (bestSlot != -1 && selectedSlot != bestSlot) {
			selectedSlot = bestSlot;
		}
	}
}