#include "Timer.h"
#include "../../../../../../SDK/Offsets.hpp"
#include "../../../../../../SDK/World/EnttLookup.h"
#include "../../../../../../Utils/Logger.h"
#include <cmath>

static bool readFloatSafe(uintptr_t addr, float& outVal) {
	if (!EnttLookup::isReadableRange(addr, sizeof(float)))
		return false;
	__try {
		outVal = *reinterpret_cast<const float*>(addr);
		return std::isfinite(outVal);
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static bool writeFloatProtected(float* dst, float val) {
	if (!dst || !EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(dst), sizeof(float)))
		return false;
	__try {
		DWORD oldProtect = 0;
		if (VirtualProtect(dst, sizeof(float), PAGE_EXECUTE_READWRITE, &oldProtect)) {
			*dst = val;
			DWORD unused = 0;
			VirtualProtect(dst, sizeof(float), oldProtect, &unused);
			return true;
		}
		*dst = val;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static bool isDefaultTimerFloat(float v) {
	return std::isfinite(v) && fabsf(v - Offsets::Minecraft::defaultTps) < 0.01f;
}

static bool isActiveTimerFloat(float v) {
	return std::isfinite(v) && v >= 0.5f && v <= 500.0f;
}

Timer::Timer() : Module("Timer", "Modify TPS (ticks per second) of game", Category::MISC) {
	registerSetting(new SliderSetting<int>("TPS", "ticks per second", &timerValue, 40, 1, 200));
}

bool Timer::resolveTimers() {
	if (simTimerPtr && renderTimerPtr) {
		float sv = 0.f;
		float rv = 0.f;
		if (readFloatSafe(reinterpret_cast<uintptr_t>(simTimerPtr), sv) &&
			readFloatSafe(reinterpret_cast<uintptr_t>(renderTimerPtr), rv) &&
			isActiveTimerFloat(sv) && isActiveTimerFloat(rv)) {
			return true;
		}
		simTimerPtr = nullptr;
		renderTimerPtr = nullptr;
	}

	ULONGLONG now = GetTickCount64();
	if ((now - lastResolveAttemptMs) < 500)
		return false;
	lastResolveAttemptMs = now;

	ClientInstance* ci = Game::clientInstance;
	if (!ci || !EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(ci), 0x280))
		return false;

	uintptr_t ciBase = reinterpret_cast<uintptr_t>(ci);
	for (uintptr_t ciOff = 0xA0; ciOff <= 0x260; ciOff += sizeof(uintptr_t)) {
		uintptr_t obj = 0;
		__try {
			obj = *reinterpret_cast<uintptr_t*>(ciBase + ciOff);
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			obj = 0;
		}
		if (!EnttLookup::isReadableRange(obj, 0x160))
			continue;

		for (uintptr_t mOff = 0x80; mOff <= 0x150; mOff += sizeof(uintptr_t)) {
			uintptr_t p0 = 0;
			uintptr_t p1 = 0;
			__try {
				p0 = *reinterpret_cast<uintptr_t*>(obj + mOff);
				p1 = *reinterpret_cast<uintptr_t*>(obj + mOff + sizeof(uintptr_t));
			}
			__except (EXCEPTION_EXECUTE_HANDLER) {
				p0 = 0;
				p1 = 0;
			}
			if (p0 == p1)
				continue;
			float v0 = 0.f;
			float v1 = 0.f;
			if (readFloatSafe(p0, v0) && readFloatSafe(p1, v1) && isDefaultTimerFloat(v0) && isDefaultTimerFloat(v1)) {
				simTimerPtr = reinterpret_cast<float*>(p0);
				renderTimerPtr = reinterpret_cast<float*>(p1);
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
				logF("[Timer] resolved ciOff=0x%llX mcOff=0x%llX sim=%p render=%p",
					static_cast<unsigned long long>(ciOff),
					static_cast<unsigned long long>(mOff),
					(void*)simTimerPtr,
					(void*)renderTimerPtr);
#endif
				return true;
			}
		}
	}

#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
	logF("[Timer] failed to locate 20.0f timer pair from ci=%p", (void*)ci);
#endif
	return false;
}

bool Timer::writeTps(float tps) {
	if (!resolveTimers())
		return false;
	bool ok0 = writeFloatProtected(simTimerPtr, tps);
	bool ok1 = writeFloatProtected(renderTimerPtr, tps);
	return ok0 && ok1;
}

void Timer::onEnable() {
	float clamped = static_cast<float>(timerValue < 1 ? 1 : (timerValue > 200 ? 200 : timerValue));
	writeTps(clamped);
}

void Timer::onDisable() {
	if (simTimerPtr && renderTimerPtr) {
		writeFloatProtected(simTimerPtr, Offsets::Minecraft::defaultTps);
		writeFloatProtected(renderTimerPtr, Offsets::Minecraft::defaultTps);
	}
}

void Timer::onClientTick() {
	float clamped = static_cast<float>(timerValue < 1 ? 1 : (timerValue > 200 ? 200 : timerValue));
	writeTps(clamped);
}
