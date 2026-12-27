#pragma once
#include "../../ModuleBase/Module.h"

class Phase : public Module {
private:
	float origHeight = 1.8f;
	bool hasOrigHeight = false;
public:
	Phase();

	void onDisable() override;
	void onClientTick() override;
	void onNormalTick(LocalPlayer* localPlayer) override;
	void onLevelTick(Level* level) override;
};
