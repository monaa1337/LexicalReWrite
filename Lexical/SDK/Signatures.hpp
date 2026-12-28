#pragma once
#include <Windows.h>
#include <Psapi.h>
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <string_view>
#include <vector>
#include "Offsets.hpp"

namespace Signatures {
	enum class ResolveMode : uint8_t {
		Direct,
		CallTarget,
		RipPointer
	};

	struct PatternByte {
		uint8_t value;
		bool wildcard;
	};

	struct SignatureEntry {
		const char* name;
		const char* pattern;
		ResolveMode mode;
		uintptr_t* target;
	};

	struct ValidationReport {
		size_t total = 0;
		size_t ok = 0;
		size_t missing = 0;
		size_t empty = 0;
	};

	namespace Patterns {
		inline constexpr const char* ClientInstance_update = "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 08 05 00 00 48 8D AC 24 ? ? ? ? 0F 29 B5 ? ? ? ? 48 C7 85 ? ? ? ? ? ? ? ? 45 89 C6 89 D3";
		inline constexpr const char* ClientInstanceScreenModel_sendChatMessage = "E8 ? ? ? ? 3C ? 75 ? 48 8B 8E ? ? ? ? 48 C7 45 ? ? ? ? ? 48 8B 01 48 8B 40 ? 48 8D 55 ? FF 15 ? ? ? ? 90 48 8B 4D";
		inline constexpr const char* Options_getGamma = "48 83 EC 38 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 ? 48 8B 01 48 8B 40 08 48 8D 54 24 ? 41 B8 32 00 00 00";
		inline constexpr const char* Options_getViewPerspective = "48 83 EC 38 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 ? 48 8B 01 48 8B 40 08 48 8D 54 24 ? 41 B8 03 00 00 00";
		inline constexpr const char* ScreenView_setUpAndRender = "E8 ? ? ? ? 90 48 8B 4B ? 48 85 C9 74 ? 48 8B 01 48 8B 40 ? 48 89 FA FF 15 ? ? ? ? 90 48 8D 4D";
		inline constexpr const char* BaseActorRenderContext_Constructor = "55 41 57 41 56 56 57 53 48 83 EC ? 48 8D 6C 24 ? 48 C7 45 ? ? ? ? ? 4C 89 C6 48 89 D7 49 89 CF";
		inline constexpr const char* ItemInHandRenderer_render = "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC ? ? ? ? 48 8D AC 24 ? ? ? ? 44 0F 29 A5 ? ? ? ? 44 0F 29 9D ? ? ? ? 44 0F 29 95 ? ? ? ? 44 0F 29 8D ? ? ? ? 44 0F 29 85 ? ? ? ? 0F 29 BD ? ? ? ? 0F 29 B5 ? ? ? ? 48 C7 85 ? ? ? ? FE FF FF FF 44 88 8D";
		inline constexpr const char* ItemRenderer_renderGuiItemNew = "E8 ? ? ? ? 90 48 8D 55 ? 4C 8D 85 ? ? ? ? 48 89 F1 E8 ? ? ? ? 90 80 BF";
		inline constexpr const char* Tessellator_begin = "56 57 55 53 48 83 EC ? 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 ? 80 B9 ? ? ? ? ? 0F 85 ? ? ? ? 48 89 CE 80 B9";
		inline constexpr const char* Tessellator_vertex = "41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC ? 44 0F 29 4C 24 ? 44 0F 29 44 24 ? 0F 29 7C 24 ? 0F 29 74 24 ? 8B 81";
		inline constexpr const char* Tessellator_color = "80 B9 ? ? ? ? ? 0F 85 ? ? ? ? F3 0F 10 05 ? ? ? ? F3 0F 59 C8";
		inline constexpr const char* MobEquipmentPacket_MobEquipmentPacket = "55 41 56 56 57 53 48 81 EC 90 00 00 00 48 8D AC 24 ? ? ? ? 48 C7 45 ? ? ? ? ? 44 89 CF";
		inline constexpr const char* MeshHelpers_renderMeshImmediately = "55 41 57 41 56 41 54 56 57 53 48 81 EC ? ? ? ? 48 8D AC 24 ? ? ? ? 48 C7 85 ? ? ? ? ? ? ? ? 80 BA ? ? ? ? ? 0F 85 ? ? ? ? 4C 89 CF";
		inline constexpr const char* LevelRenderer_renderLevel = "E8 ? ? ? ? 31 FF 48 8B 86 ? ? ? ? 48 85 C0 75";
		inline constexpr const char* LevelRendererPlayer_getFov = "56 57 53 48 83 EC ? 44 0F 29 44 24 50 0F 29 7C 24 40 0F 29 74 24 30 44 89 C3 0F 28 F1";
		inline constexpr const char* LevelRendererPlayer_renderHitSelect = "55 41 57 41 56 41 54 56 57 53 48 81 EC ? ? ? ? 48 8D AC 24 ? ? ? ? 44 0F 29 85 ? ? ? ? 0F 29 BD ? ? ? ? 0F 29 B5 ? ? ? ? 48 C7 85 ? ? ? ? ? ? ? ? 4C 89 CB 4D 89 C7";
		inline constexpr const char* Actor_getNameTag = "56 48 83 EC ? 48 8B 81 ? ? ? ? 48 85 C0 74 ? 8B 50 ? 48 8B 08 29 CA 81 E2 ? ? ? ? 48 8D 05";
		inline constexpr const char* Actor_getEffect = "48 83 EC 28 8B 42 ? 48 8B 51";
		inline constexpr const char* Actor_setPos = "56 57 48 83 EC 28 48 89 D6 48 89 CF 66 0F 6E 02";
		inline constexpr const char* InventoryTransaction_addAction = "55 41 57 41 56 41 54 56 57 53 48 81 EC 60 02 00 00 48 8D AC 24 ? ? ? ? 48 C7 85 ? ? ? ? ? ? ? ? 48 89 D7 48 89 CE 8B 02";
		inline constexpr const char* ItemStackBase_CopyConstructor = "55 56 57 48 81 EC 80 00 00 00 48 8D AC 24 ? ? ? ? 48 C7 45 ? ? ? ? ? 48 89 D6 48 8D 05 ? ? ? ? 48 89 01";
		inline constexpr const char* ItemStack_EMPTY_ITEM = "48 89 05 ? ? ? ? 0F B6 05 ? ? ? ? FE C8 3C FD 77 ? 48 8D 0D ? ? ? ?";
		inline constexpr const char* Item_getDamageValue = "56 57 48 83 EC ? 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 ? 48 8B 41 ? 48 85 C0 74 ? 48 83 38";
		inline constexpr const char* NetworkItemStackDescriptor_Constructor = "55 56 57 53 48 83 EC 68 48 8D 6C 24 ? 48 C7 45 ? ? ? ? ? 48 89 D6 48 89 CB 0F B6 7A";
		inline constexpr const char* MinecraftPackets_createPacket = "56 48 83 EC ? 48 89 CE 81 FA";
		inline constexpr const char* InventoryTransactionPacket_Constructor = "55 56 57 53 48 81 EC B8 01 00 00 48 8D AC 24 ? ? ? ? 0F 29 B5 ? ? ? ? 48 C7 85 ? ? ? ? ? ? ? ? 48 89 CE";
		inline constexpr const char* KeyPressFunc = "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC ? ? ? ? 48 8D AC 24 ? ? ? ? 48 C7 45 30 FE FF FF FF 41 89 D4";
		inline constexpr const char* KeyUpFunc = "55 41 57 41 56 41 55 41 54 56 57 53 48 83 EC ? 48 8D 6C 24 70 48 C7 45 00 FE FF FF FF 41 89 D7";
		inline constexpr const char* KeyMouseFunc = "41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC ? 44 89 CF 44 89 C3 89 D5 48 89 CE 44 8B B4 24";
		inline constexpr const char* AppPlatform_lockCursor = "56 57 53 48 83 EC ? 48 89 CE 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 58 80 B9 ? ? ? ? 00";
		inline constexpr const char* AppPlatform_releaseCursor = "56 57 48 83 EC ? 48 89 CE B9 ? ? ? ? FF 15";
		inline constexpr const char* AppPlatform_setCursorShape = "56 48 83 EC ? 89 D0 48 89 CE BA 00 7F 00 00";
		inline constexpr const char* ClientInstance_getRegion = "56 57 48 83 EC ? 48 8D 91";
		inline constexpr const char* ClientInstance_getLocalPlayer = "48 83 EC ? 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 40 48 8D 91";
		inline constexpr const char* Mob_setSprinting = "56 53 48 83 EC ? 48 8B 81 ? ? ? ? 48 85 C0 0F 84";
		inline constexpr const char* Mob_getItemUseDuration = "48 8B 51 10 8B 49 18 8B 42 50 4C 8B 42 48 44 29 C0 C1 E8 03 FF C8 25 EF 0A B9 05";
		inline constexpr const char* Player_displayClientMessage = "55 56 57 53 48 83 EC ? 48 8D 6C 24 40 48 C7 45 00 FE FF FF FF 4C 89 CE 4C 89 C7 48 89 D3 48 8B 89";
		inline constexpr const char* Level_getHitResult = "48 8B 81 ? ? ? ? C3 CC CC CC CC CC CC CC CC 55 56 57 53 48 83 EC ? 48 8D 6C 24 30 48 C7 45 00 FE FF FF FF 48 89 CE";
		inline constexpr const char* Level_getLiquidHitResult = "B8 88 00 00 00 48 03 81 ? ? ? ? C3";
		inline constexpr const char* CauseHurtCamFunc = "55 41 57 41 56 41 54 56 57 53 48 81 EC C0 00 00 00 48 8D AC 24 ? ? ? ? 48 C7 45 ? ? ? ? ? 48 89 CE 0F B6 CA";
		inline constexpr const char* MobEffectListPtr = "48 8D 15 ? ? ? ? 48 8B 0C CA 48 85 C9 74 ? 48 8B 11";
		inline constexpr const char* PlayerVTable = "48 8D 05 ? ? ? ? 48 89 07 66 0F EF C0 F3 0F 7F 87";
		inline constexpr const char* GameModeVTable = "48 8D 05 ? ? ? ? 48 89 01 48 89 51 08 48 C7 41 ? ? ? ? ? C7 41 ? ? ? ? ?";
		inline constexpr const char* LevelVTable = "48 8D 05 ? ? ? ? 48 89 07 48 8D 05 ? ? ? ? 48 89 47 ? 48 8D 05 ? ? ? ? 48 89 BD";
		inline constexpr const char* ItemStackVTable = "48 8D 05 ? ? ? ? 48 89 05 ? ? ? ? 0F B6 05 ? ? ? ? FE C8";
		inline constexpr const char* ComplexInventoryTransactionVTable = "48 8D 05 ? ? ? ? 48 89 01 48 83 C1 10 E8 ? ? ? ? 40 F6 C7 01 74 ? BA 68 00 00 00";
		inline constexpr const char* bgfx_d3d12_flip = "41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC ? 48 83 B9 ? ? ? ? 00";
		inline constexpr const char* GuiData_displayClientMessage = "55 56 53 48 81 EC ? ? ? ? 48 8D AC 24 ? ? ? ? 48 C7 85 ? ? ? ? FE FF FF FF 44 88 C3";
		inline constexpr const char* GuiMessageVector_emplaceBack = "E8 ? ? ? ? 90 4C 8B B6 ? ? ? ? 48 8B 9E ? ? ? ? 48 89 D8";
		inline constexpr const char* GuiData_addMessage = "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC B8 01 00 00 48 8D AC 24 80 00 00 00 48 C7 85 ? ? ? ? FE FF FF FF 44 89 85 ? ? ? ? 48 89 CE";
		inline constexpr const char* GuiData_displayChatMessage = "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC E8 01 00 00 48 8D AC 24 80 00 00 00 48 C7 85 60 01 00 00 FE FF FF FF 44 89 CF 4C 89 C3 49 89 D6 48";
		inline constexpr const char* Mob_getCurrentSwingDuration = "56 57 53 48 83 EC 20 89 D3 48 89 CE BA 03 00 00 00";
		inline constexpr const char* GetCameraComponent_distanceCall = "48 85 C0 74 06 F3 44 0F";
		inline constexpr const char* ActorLerpMotion_networkSender = "48 8D 57 38 48 8B CE 48";
		inline constexpr const char* SurvivalReach = "F3 0F ? ? ? ? ? ? 44 0F ? ? 76 ? C6 44 24 64";
		inline constexpr const char* GlintColorMul = "0F 59 0D ? ? ? ? 0F 29 8C 24 90 00 00 00 49 8B 45 00 48 8B 40 08";
		inline constexpr const char* ActorRenderDispatcher_ctorCall = "E8 ? ? ? ? 0F 57 C0 0F 11 85 ? ? ? ? 48 8D 95 ? ? ? ? 48 8B 8F";
		inline constexpr const char* ActorRenderDispatcher_renderFunc = "48 8B C4 53 55 56 57 41 56 48 81 EC ? ? ? ? 0F 29 70 C8 48 8B F2";
		inline constexpr const char* Actor_setInvisible = "48 89 74 24 ? 57 48 83 EC 50 48 8B 01 0F B6 F2 48 8B F9 48 8B 80 ? ? ? ? FF 15 ? ? ? ? 40 3A C6";
		inline constexpr const char* MaterialCreator_ptr = "48 8B 05 ? ? ? ? 48 8D 55 ? 48 8D 0D ? ? ? ? 48 8B 40 ? FF 15 ? ? ? ? 48 8B F8";
		inline constexpr const char* Actor_attack = "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC ? ? ? ? 48 8D AC 24 ? ? ? ? 0F 29 B5 ? ? ? ? 48 C7 85 ? ? ? ? FE FF FF FF 4D 89 CD 4D 89 C6";
	}

	inline int hexNibble(char c) {
		if (c >= '0' && c <= '9') return c - '0';
		if (c >= 'a' && c <= 'f') return c - 'a' + 10;
		if (c >= 'A' && c <= 'F') return c - 'A' + 10;
		return -1;
	}

	inline std::vector<PatternByte> parsePattern(std::string_view pattern) {
		std::vector<PatternByte> out;
		out.reserve(pattern.size() / 2);
		size_t i = 0;
		while (i < pattern.size()) {
			while (i < pattern.size() && (pattern[i] == ' ' || pattern[i] == '\t' || pattern[i] == '\r' || pattern[i] == '\n'))
				++i;
			if (i >= pattern.size())
				break;
			if (pattern[i] == '?') {
				++i;
				if (i < pattern.size() && pattern[i] == '?')
					++i;
				out.push_back({ 0, true });
				continue;
			}
			int hi = hexNibble(pattern[i++]);
			if (hi < 0 || i >= pattern.size())
				return {};
			int lo = hexNibble(pattern[i++]);
			if (lo < 0)
				return {};
			out.push_back({ static_cast<uint8_t>((hi << 4) | lo), false });
		}
		return out;
	}

	struct ScanRegion {
		const uint8_t* start;
		size_t size;
	};

	inline const std::vector<ScanRegion>& getReadableRegions(const uint8_t* base, size_t size) {
		static const uint8_t* cachedBase = nullptr;
		static size_t cachedSize = 0;
		static std::vector<ScanRegion> regions;
		if (cachedBase == base && cachedSize == size && !regions.empty())
			return regions;
		regions.clear();
		regions.reserve(16);
		cachedBase = base;
		cachedSize = size;
		const uint8_t* cursor = base;
		const uint8_t* limit = base + size;
		while (cursor < limit) {
			MEMORY_BASIC_INFORMATION mbi{};
			if (VirtualQuery(cursor, &mbi, sizeof(mbi)) == 0)
				break;
			const uint8_t* regionStart = reinterpret_cast<const uint8_t*>(mbi.BaseAddress);
			const uint8_t* regionEnd = regionStart + mbi.RegionSize;
			if (regionEnd > limit)
				regionEnd = limit;
			const bool readable = mbi.State == MEM_COMMIT &&
				(mbi.Protect & (PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY | PAGE_READONLY | PAGE_READWRITE)) &&
				!(mbi.Protect & PAGE_GUARD);
			if (readable && regionEnd > regionStart)
				regions.push_back({ regionStart, static_cast<size_t>(regionEnd - regionStart) });
			cursor = regionEnd;
		}
		return regions;
	}

	inline uintptr_t scanModule(const uint8_t* base, size_t size, const std::vector<PatternByte>& bytes) {
		if (!base || bytes.empty() || bytes.size() > size)
			return 0;
		const size_t patLen = bytes.size();
		size_t firstFixed = 0;
		while (firstFixed < patLen && bytes[firstFixed].wildcard)
			++firstFixed;
		if (firstFixed == patLen)
			return reinterpret_cast<uintptr_t>(base);
		const uint8_t anchor = bytes[firstFixed].value;
		const auto& regions = getReadableRegions(base, size);
		for (const auto& reg : regions) {
			if (reg.size < patLen)
				continue;
			const uint8_t* searchStart = reg.start + firstFixed;
			size_t searchLen = reg.size - patLen + 1;
			while (searchLen > 0) {
				const uint8_t* hit = reinterpret_cast<const uint8_t*>(std::memchr(searchStart, anchor, searchLen));
				if (!hit)
					break;
				const uint8_t* cand = hit - firstFixed;
				bool matched = true;
				for (size_t j = 0; j < patLen; ++j) {
					if (!bytes[j].wildcard && cand[j] != bytes[j].value) {
						matched = false;
						break;
					}
				}
				if (matched)
					return reinterpret_cast<uintptr_t>(cand);
				size_t advance = static_cast<size_t>(hit - searchStart) + 1;
				searchStart += advance;
				searchLen -= advance;
			}
		}
		return 0;
	}

	inline uintptr_t resolveAddress(uintptr_t hit, ResolveMode mode) {
		if (!hit)
			return 0;
		if (mode == ResolveMode::Direct)
			return hit;
		if (mode == ResolveMode::CallTarget) {
			int32_t rel = *reinterpret_cast<int32_t*>(hit + 1);
			return hit + 5 + rel;
		}
		int32_t rel = *reinterpret_cast<int32_t*>(hit + 3);
		return hit + 7 + rel;
	}

	inline uintptr_t scanPattern(std::string_view pattern, ResolveMode mode = ResolveMode::Direct) {
		static const uint8_t* modBase = nullptr;
		static size_t modSize = 0;
		if (!modBase) {
			HMODULE hMod = GetModuleHandleA("Minecraft.Windows.exe");
			if (!hMod)
				return 0;
			MODULEINFO info{};
			if (!GetModuleInformation(GetCurrentProcess(), hMod, &info, sizeof(info)))
				return 0;
			modBase = reinterpret_cast<const uint8_t*>(info.lpBaseOfDll);
			modSize = static_cast<size_t>(info.SizeOfImage);
		}
		auto parsed = parsePattern(pattern);
		if (parsed.empty())
			return 0;
		return resolveAddress(scanModule(modBase, modSize, parsed), mode);
	}

	inline ValidationReport validateAndPopulate(const SignatureEntry* entries, size_t count, const char* logPath = "lexical_sig_report.log") {
		ValidationReport report{};
		report.total = count;
		FILE* logFile = nullptr;
		if (logPath && logPath[0] != '\0')
			fopen_s(&logFile, logPath, "w");
		if (logFile)
			fprintf(logFile, "TargetVersion=%s Total=%zu\n", Offsets::TargetVersion, count);
		for (size_t i = 0; i < count; ++i) {
			const auto& e = entries[i];
			if (!e.pattern || e.pattern[0] == '\0') {
				if (e.target)
					*e.target = 0;
				++report.empty;
				if (logFile)
					fprintf(logFile, "[EMPTY]   %-42s\n", e.name);
				continue;
			}
			uintptr_t addr = scanPattern(e.pattern, e.mode);
			if (e.target)
				*e.target = addr;
			if (addr != 0) {
				++report.ok;
				if (logFile)
					fprintf(logFile, "[OK]      %-42s 0x%llX\n", e.name, static_cast<unsigned long long>(addr));
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
				printf("[SIG] %-42s : OK (0x%llX)\n", e.name, static_cast<unsigned long long>(addr));
#endif
			}
			else {
				++report.missing;
				if (logFile)
					fprintf(logFile, "[MISSING] %-42s %s\n", e.name, e.pattern);
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
				printf("[SIG] %-42s : MISSING (0x0)\n", e.name);
#endif
			}
		}
		if (logFile) {
			fprintf(logFile, "Summary: OK=%zu MISSING=%zu EMPTY=%zu\n", report.ok, report.missing, report.empty);
			fclose(logFile);
		}
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		printf("[SIG] Summary: OK=%zu MISSING=%zu EMPTY=%zu (version %s)\n", report.ok, report.missing, report.empty, Offsets::TargetVersion);
		fflush(stdout);
#endif
		return report;
	}
}
