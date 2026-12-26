#pragma once
#include "../../ModuleBase/Module.h"

class ReverseStep : public Module {
public:
	ReverseStep();
	virtual void onClientTick() override;
	virtual void onNormalTick(LocalPlayer* actor) override;
};