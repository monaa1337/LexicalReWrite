#pragma once
#include "../FuncHook.h"

class GetGammaHook : public FuncHook {
private:
	using func_t = float(__thiscall*)(__int64);
	static inline func_t oFunc;

	static bool tryReadOptionName(uintptr_t* entry, char* outBuf, size_t outBufSize, bool** outBoolSetting) {
		if (!entry || !outBuf || outBufSize == 0 || !outBoolSetting)
			return false;
		__try {
			uintptr_t* info = *reinterpret_cast<uintptr_t**>(reinterpret_cast<uintptr_t>(entry) + 0x8);
			if (!info || reinterpret_cast<uintptr_t>(info) < 0x10000)
				return false;
			auto* raw = reinterpret_cast<const uint8_t*>(info) + 0x1A8;
			size_t len = *reinterpret_cast<const size_t*>(raw + 16);
			size_t cap = *reinterpret_cast<const size_t*>(raw + 24);
			if (len == 0 || len >= outBufSize || cap < len || cap > 512)
				return false;
			const char* ptr = (cap >= 16) ? *reinterpret_cast<const char* const*>(raw) : reinterpret_cast<const char*>(raw);
			if (!ptr || reinterpret_cast<uintptr_t>(ptr) < 0x10000)
				return false;
			memcpy(outBuf, ptr, len);
			outBuf[len] = '\0';
			*outBoolSetting = reinterpret_cast<bool*>(reinterpret_cast<uintptr_t>(entry) + 0x10);
			return true;
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			return false;
		}
	}

	static bool tryReadListEntry(uintptr_t** list, uint16_t idx, uintptr_t*& outEntry) {
		outEntry = nullptr;
		if (!list)
			return false;
		__try {
			outEntry = list[idx];
			return true;
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			return false;
		}
	}

	static float GetGammaCallback(__int64 a1) {

		static bool initPtr = false;
		if (!initPtr && a1 != 0) {
			uintptr_t** list = reinterpret_cast<uintptr_t**>(a1 + 0x20);
			ChunkBorders* chunkBordersMod = ModuleManager::getModule<ChunkBorders>();
			NoRender* noRenderMod = ModuleManager::getModule<NoRender>();

			int obtainedSettings = 0;
			char nameBuf[128]{};
			for (uint16_t i = 0; i < 837; i++) {
				bool* boolSetting = nullptr;
				uintptr_t* entry = nullptr;
				if (!tryReadListEntry(list, i, entry))
					break;
				if (!tryReadOptionName(entry, nameBuf, sizeof(nameBuf), &boolSetting))
					continue;

				if (chunkBordersMod && strcmp(nameBuf, "options.dev_showChunkMap") == 0) {
					chunkBordersMod->showChunkBorderBoolPtr = boolSetting;
					obtainedSettings++;
				}
				else if (noRenderMod && strcmp(nameBuf, "options.dev_disableRenderWeather") == 0) {
					noRenderMod->noWeatherBoolPtr = boolSetting;
					obtainedSettings++;
				}
				else if (noRenderMod && strcmp(nameBuf, "options.dev_disableRenderEntities") == 0) {
					noRenderMod->noEntitiesBoolPtr = boolSetting;
					obtainedSettings++;
				}
				else if (noRenderMod && strcmp(nameBuf, "options.dev_disableRenderBlockEntities") == 0) {
					noRenderMod->noBlockEntitiesBoolPtr = boolSetting;
					obtainedSettings++;
				}
				else if (noRenderMod && strcmp(nameBuf, "options.dev_disableRenderParticles") == 0) {
					noRenderMod->noParticlesBoolPtr = boolSetting;
					obtainedSettings++;
				}

				if (obtainedSettings == 5)
					break;
			}
			initPtr = true;
		}

		static Fullbright* fullBrightMod = ModuleManager::getModule<Fullbright>();
		if (fullBrightMod && fullBrightMod->isEnabled())
			return 12.f;

		return oFunc ? oFunc(a1) : 1.f;
	}
public:
	GetGammaHook() {
		OriginFunc = (void*)&oFunc;
		func = (void*)&GetGammaCallback;
	}
};