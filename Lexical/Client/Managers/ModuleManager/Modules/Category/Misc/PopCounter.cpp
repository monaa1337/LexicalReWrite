#include "PopCounter.h"

using namespace std;
PopCounter::PopCounter() : Module("PopCounter", "Counter Pop", Category::MISC) {
}

static std::vector<Actor*> playerlist;


void PopCounter::onClientTick() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp) return;
	onNormalTick(lp);
}

void PopCounter::onNormalTick(LocalPlayer* actor) {
	playerlist.clear();
	LocalPlayer* player = Game::getLocalPlayer();
	if (!player) return;
	Level* level = player->getlevel();
	if (!level) return;
	Vec3<float> lpPos = player->getPos();
	const auto& actors = level->getRuntimeActorListRef();
	for (Actor* target : actors) {
		if (!target || target == player) continue;
		if (TargetUtil::isTargetValid(target, false, 50.f)) {
			float dist = target->getPos().dist(lpPos);
			if (dist < 50.f) playerlist.push_back(target);
		}
	}
	if (!playerlist.empty()) {
		if (popcounts > 37) {
			popcounts = 0;
		}
		ItemStack* offhand = playerlist[0]->getOffhandSlot();
		if (!offhand) return;
		if (!offhand->item) {
			if (!totem) {
				ItemStack* stack = playerlist[0]->getArmor(1);
				std::string* namePtr = playerlist[0]->getNameTag();
				if (stack && stack->item && namePtr) {
					popcounts += 1;
					Game::DisplayClientMessage("[%sLexical%s] %s%s%s popped %s%i%s totems!",
						MCTF::GRAY, MCTF::RESET,
						MCTF::RED, namePtr->c_str(), MCTF::GRAY,
						MCTF::DARK_GREEN, popcounts, MCTF::RESET);
					totem = true;
				}
			}
		}
		else {
			totem = false;
		}
	}
}