#pragma once
#include "../../../Utils/MemoryUtil.h"
#include "../../Network/PacketSender.h"
#include "../Physical/HitResult.h"
#include "../../Offsets.hpp"
#include <vector>

class Actor;
class mcUUID {
public:
	uint64_t mostSig, leastSig;
};
class PlayerListEntry {
public:
	uint64_t id; // This is the ActorUniqueID
	mcUUID UUID;
	std::string name, XUID, platformOnlineId;
	int buildPlatform;
	char filler[0x164];
	//SerializedSkin skin;
	bool isTeacher, isHost;
};
#pragma once

#include <cstdint>
#include <concepts>
#include <libhat.hpp>
class Level {
public:

	static std::vector<std::pair<mcUUID, PlayerListEntry>>
		copyMapInAlphabeticalOrder(const std::unordered_map<mcUUID, PlayerListEntry>& sourceMap) {
		std::vector<std::pair<mcUUID, PlayerListEntry>> sortedPairs(sourceMap.begin(), sourceMap.end());

		// Sort the vector based on the 'name' field
		std::sort(sortedPairs.begin(), sortedPairs.end(), [](const auto& a, const auto& b) {
			return a.second.name < b.second.name;
			});

		return sortedPairs;
	}
	std::unordered_map<mcUUID, PlayerListEntry>& getPlayerMap() {
		return hat::member_at<std::unordered_map<mcUUID, PlayerListEntry>>(this, Offsets::Level::playerMap);
	}
	struct RawActorVector {
		Actor** begin = nullptr;
		Actor** end = nullptr;
		Actor** cap = nullptr;
	};

	static bool tryCopyRawActors(Level* lvl, Actor** dst, size_t maxCount, size_t& outCount) {
		outCount = 0;
		if (!lvl || reinterpret_cast<uintptr_t>(lvl) < 0x10000 || !dst || maxCount == 0)
			return false;
		RawActorVector raw;
		__try {
			MemoryUtil::CallVFunc<Offsets::Level::vtGetRuntimeActorList, RawActorVector*>(lvl, &raw);
			if (!raw.begin || reinterpret_cast<uintptr_t>(raw.begin) < 0x10000 || raw.end < raw.begin)
				return false;
			ptrdiff_t count = raw.end - raw.begin;
			if (count <= 0 || count > 4096)
				return false;
			size_t toCopy = static_cast<size_t>(count);
			if (toCopy > maxCount)
				toCopy = maxCount;
			size_t outIdx = 0;
			for (size_t i = 0; i < toCopy; ++i) {
				Actor* a = raw.begin[i];
				uintptr_t ap = reinterpret_cast<uintptr_t>(a);
				if (ap >= 0x10000 && ap < 0x00007FFFFFFFFFFF && (ap & 0x7) == 0) {
					dst[outIdx++] = a;
				}
			}
			outCount = outIdx;
			return true;
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			outCount = 0;
			return false;
		}
	}

	const std::vector<Actor*>& getRuntimeActorListRef() {
		static std::vector<Actor*> cached;
		static Level* lastLevel = nullptr;
		static ULONGLONG lastFetchMs = 0;

		ULONGLONG now = GetTickCount64();
		if (this != lastLevel || (now - lastFetchMs) >= 50) {
			lastLevel = this;
			lastFetchMs = now;
			Actor* temp[4096];
			size_t count = 0;
			cached.clear();
			if (tryCopyRawActors(this, temp, 4096, count) && count > 0) {
				cached.assign(temp, temp + count);
			}
		}
		return cached;
	}

	std::vector<Actor*> getRuntimeActorList() {
		return getRuntimeActorListRef();
	}


	PacketSender* getPacketSender() {
		return MemoryUtil::CallVFunc<Offsets::Level::vtGetPacketSender, PacketSender*>(this);
	}

	HitResult* getHitResult() {
		return MemoryUtil::CallVFunc<Offsets::Level::vtGetHitResult, HitResult*>(this);
	}
};
