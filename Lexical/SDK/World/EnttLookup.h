#pragma once
#include <cstdint>
#include <cstddef>
#include <Windows.h>

namespace EnttLookup {
	inline constexpr uint32_t HASH_AABB_SHAPE = 0xbac1b3cf;
	inline constexpr uint32_t HASH_ACTOR_ROTATION = 0x75df36b7;
	inline constexpr uint32_t HASH_ACTOR_TYPE = 0x4f6ba419;
	inline constexpr uint32_t HASH_MOB_HURT_TIME = 0xd7a3585c;
	inline constexpr uint32_t HASH_RENDER_POSITION = 0xe53c7221;
	inline constexpr uint32_t HASH_STATE_VECTOR = 0x1b5d5238;

	inline bool isValidPtr(uintptr_t p) {
		return p >= 0x10000 && p < 0x00007FFFFFFFFFFF && (p & 0x7) == 0;
	}

	inline uintptr_t findStorageByHash(uintptr_t registry, uint32_t hash) {
		if (!isValidPtr(registry))
			return 0;
		__try {
			uintptr_t buckets = *reinterpret_cast<uintptr_t*>(registry + 0x48);
			uintptr_t bucketsEnd = *reinterpret_cast<uintptr_t*>(registry + 0x50);
			uintptr_t packed = *reinterpret_cast<uintptr_t*>(registry + 0x68);
			if (!isValidPtr(buckets) || !isValidPtr(packed) || bucketsEnd <= buckets)
				return 0;
			size_t bucketCount = (bucketsEnd - buckets) >> 3;
			if (bucketCount == 0 || bucketCount > 0x100000)
				return 0;
			size_t mask = bucketCount - 1;
			uint64_t idx = *reinterpret_cast<uint64_t*>(buckets + (static_cast<size_t>(hash) & mask) * 8);
			for (int steps = 0; steps < 64 && idx != ~0ULL; ++steps) {
				if (idx > 0x100000)
					return 0;
				uintptr_t entry = packed + (idx << 5);
				uint32_t key = *reinterpret_cast<uint32_t*>(entry + 0x08);
				if (key == hash) {
					uintptr_t storage = *reinterpret_cast<uintptr_t*>(entry + 0x10);
					return isValidPtr(storage) ? storage : 0;
				}
				idx = *reinterpret_cast<uint64_t*>(entry + 0x00);
			}
			return 0;
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			return 0;
		}
	}

	inline void* getComponentPtrRaw(const void* actor, uint32_t hash, size_t elemSize) {
		if (!actor || !isValidPtr(reinterpret_cast<uintptr_t>(actor)))
			return nullptr;
		__try {
			uintptr_t base = reinterpret_cast<uintptr_t>(actor);
			uintptr_t registry = *reinterpret_cast<uintptr_t*>(base + 0x10);
			uint32_t entity = *reinterpret_cast<uint32_t*>(base + 0x18);
			if (!isValidPtr(registry) || entity == 0xFFFFFFFFu)
				return nullptr;
			uintptr_t storage = findStorageByHash(registry, hash);
			if (!storage)
				return nullptr;
			uintptr_t sparseBegin = *reinterpret_cast<uintptr_t*>(storage + 0x08);
			uintptr_t sparseEnd = *reinterpret_cast<uintptr_t*>(storage + 0x10);
			uintptr_t packedBegin = *reinterpret_cast<uintptr_t*>(storage + 0x20);
			uintptr_t packedEnd = *reinterpret_cast<uintptr_t*>(storage + 0x28);
			if (!isValidPtr(sparseBegin) || !isValidPtr(packedBegin) || sparseEnd <= sparseBegin || packedEnd <= packedBegin)
				return nullptr;
			uint32_t entIdx = entity & 0x3FFFFu;
			size_t sPage = entIdx / 4096u;
			size_t sOff = entIdx % 4096u;
			size_t sparsePages = (sparseEnd - sparseBegin) >> 3;
			if (sPage >= sparsePages)
				return nullptr;
			uintptr_t pagePtr = *reinterpret_cast<uintptr_t*>(sparseBegin + sPage * 8);
			if (!isValidPtr(pagePtr))
				return nullptr;
			uint32_t denseVal = *reinterpret_cast<uint32_t*>(pagePtr + sOff * 4);
			uint32_t pos = denseVal & 0x3FFFFu;
			if (pos == 0x3FFFFu)
				return nullptr;
			size_t packedCount = (packedEnd - packedBegin) >> 2;
			if (pos >= packedCount)
				return nullptr;
			uint32_t storedEntity = *reinterpret_cast<uint32_t*>(packedBegin + pos * 4);
			if (storedEntity != entity)
				return nullptr;
			uintptr_t payloadBegin = *reinterpret_cast<uintptr_t*>(storage + 0x50);
			uintptr_t payloadEnd = *reinterpret_cast<uintptr_t*>(storage + 0x58);
			if (!isValidPtr(payloadBegin) || payloadEnd <= payloadBegin)
				return nullptr;
			size_t pPage = pos / 1024u;
			size_t pOff = pos % 1024u;
			size_t payloadPages = (payloadEnd - payloadBegin) >> 3;
			if (pPage >= payloadPages)
				return nullptr;
			uintptr_t dataPage = *reinterpret_cast<uintptr_t*>(payloadBegin + pPage * 8);
			if (!isValidPtr(dataPage))
				return nullptr;
			return reinterpret_cast<void*>(dataPage + pOff * elemSize);
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			return nullptr;
		}
	}

	template <typename T>
	inline T* tryGet(const void* actor, uint32_t hash) {
		return reinterpret_cast<T*>(getComponentPtrRaw(actor, hash, sizeof(T)));
	}
}
