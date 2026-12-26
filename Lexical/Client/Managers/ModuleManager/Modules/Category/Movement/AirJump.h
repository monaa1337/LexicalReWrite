#pragma once
#include "../../ModuleBase/Module.h"

class AirJump : public Module {
public:
	AirJump();
	void onClientTick() override;
};