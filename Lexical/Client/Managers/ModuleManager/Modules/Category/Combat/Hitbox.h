#pragma once
#include "../../ModuleBase/Module.h"
#include <mutex>
#include <unordered_map>

class Hitbox : public Module {
private:
	struct OriginalSize {
		float width = 0.6f;
		float height = 1.8f;
	};
	float height = 2.f;
	float width = 4.f;
	bool includeMobs = false;
	std::mutex cacheMutex;
	std::unordered_map<Actor*, OriginalSize> originalSizes;

	void restoreAll(Level* level);
	void restoreSingle(Actor* entity, const OriginalSize& orig);
public:
	Hitbox();

	void onDisable() override;
	void onClientTick() override;
	void onNormalTick(LocalPlayer* localPlayer) override;
};
