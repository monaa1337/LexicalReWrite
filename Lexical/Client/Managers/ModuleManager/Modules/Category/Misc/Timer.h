#pragma once
#include "../../ModuleBase/Module.h"

class Timer : public Module {
public:
	int timerValue = 40;
private:
	float* simTimerPtr = nullptr;
	float* renderTimerPtr = nullptr;
	ULONGLONG lastResolveAttemptMs = 0;

	bool resolveTimers();
	bool writeTps(float tps);
public:
	Timer();

	void onEnable() override;
	void onDisable() override;
	void onClientTick() override;
};
