#include "Timer.h"

Timer::Timer() : Module("Timer", "Modify TPS (ticks per second) of game", Category::MISC) {
	registerSetting(new SliderSetting<int>("TPS", "ticks per second", &timerValue, 40, 0, 200));
}

static bool trySetTimerValue(Minecraft* mc, float val) {
	if (!mc || reinterpret_cast<uintptr_t>(mc) < 0x10000)
		return false;
	__try {
		if (!mc->minecraftTimer || !mc->minecraftRenderTimer)
			return false;
		*mc->minecraftTimer = val;
		*mc->minecraftRenderTimer = val;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

void Timer::onDisable() {
	if (!Game::clientInstance)
		return;
	trySetTimerValue(Game::clientInstance->minecraft, 20.0f);
}

void Timer::onClientTick() {
	if (!Game::clientInstance)
		return;
	trySetTimerValue(Game::clientInstance->minecraft, (float)timerValue);
}