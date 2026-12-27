#pragma once
#include <cstdint>
#include <cstddef>
#include <Windows.h>
#include "../Offsets.hpp"

namespace EnttLookup {
	inline constexpr uint32_t HASH_AABB_SHAPE = Offsets::Entt::HashAABBShape;
	inline constexpr uint32_t HASH_ACTOR_EQUIPMENT = Offsets::Entt::HashActorEquipment;
	inline constexpr uint32_t HASH_ACTOR_HEAD_ROTATION = Offsets::Entt::HashActorHeadRotation;
	inline constexpr uint32_t HASH_ACTOR_ROTATION = Offsets::Entt::HashActorRotation;
	inline constexpr uint32_t HASH_ACTOR_TYPE = Offsets::Entt::HashActorType;
	inline constexpr uint32_t HASH_DIMENSION_TYPE = Offsets::Entt::HashDimensionType;
	inline constexpr uint32_t HASH_HORIZONTAL_COLLISION = Offsets::Entt::HashHorizontalCollision;
	inline constexpr uint32_t HASH_MAX_AUTO_STEP = Offsets::Entt::HashMaxAutoStep;
	inline constexpr uint32_t HASH_MOB_BODY_ROTATION = Offsets::Entt::HashMobBodyRotation;
	inline constexpr uint32_t HASH_MOB_EFFECTS = Offsets::Entt::HashMobEffects;
	inline constexpr uint32_t HASH_MOB_HURT_TIME = Offsets::Entt::HashMobHurtTime;
	inline constexpr uint32_t HASH_MOVE_INPUT = Offsets::Entt::HashMoveInput;
	inline constexpr uint32_t HASH_ON_GROUND = Offsets::Entt::HashOnGround;
	inline constexpr uint32_t HASH_RENDER_POSITION = Offsets::Entt::HashRenderPosition;
	inline constexpr uint32_t HASH_RUNTIME_ID = Offsets::Entt::HashRuntimeID;
	inline constexpr uint32_t HASH_STATE_VECTOR = Offsets::Entt::HashStateVector;

	inline bool isValidPtr(uintptr_t p) {
		return p >= 0x100000000ULL && p < 0x00007FFFFFFFFFFFULL && (p & 0x7) == 0;
	}

	inline bool isReadableRange(uintptr_t addr, size_t size) {
		if (!isValidPtr(addr) || size == 0)
			return false;
		struct PageCacheEntry {
			uintptr_t page = 0;
			ULONGLONG tick = 0;
			bool valid = false;
		};
		static thread_local PageCacheEntry cache[32]{};
		uintptr_t firstPage = addr >> 12;
		uintptr_t lastPage = (addr + size - 1) >> 12;
		ULONGLONG now = GetTickCount64();
		for (uintptr_t p = firstPage; p <= lastPage; ++p) {
			PageCacheEntry& slot = cache[p & 31u];
			if (slot.page == p && (now - slot.tick) < 100) {
				if (!slot.valid)
					return false;
				continue;
			}
			MEMORY_BASIC_INFORMATION mbi{};
			bool ok = false;
			if (VirtualQuery(reinterpret_cast<const void*>(p << 12), &mbi, sizeof(mbi)) != 0) {
				ok = mbi.State == MEM_COMMIT && !(mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD));
			}
			slot.page = p;
			slot.tick = now;
			slot.valid = ok;
			if (!ok)
				return false;
		}
		return true;
	}

	inline uintptr_t findStorageByHash(uintptr_t registry, uint32_t hash) {
		if (!isReadableRange(registry, Offsets::Entt::registryPackedEnd))
			return 0;
		__try {
			uintptr_t buckets = *reinterpret_cast<uintptr_t*>(registry + Offsets::Entt::registryBuckets);
			uintptr_t bucketsEnd = *reinterpret_cast<uintptr_t*>(registry + Offsets::Entt::registryBucketsEnd);
			uintptr_t packed = *reinterpret_cast<uintptr_t*>(registry + Offsets::Entt::registryPacked);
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
		if (!actor || !isReadableRange(reinterpret_cast<uintptr_t>(actor), Offsets::Actor::entityId + sizeof(uint32_t)))
			return nullptr;
		__try {
			uintptr_t base = reinterpret_cast<uintptr_t>(actor);
			uintptr_t registry = *reinterpret_cast<uintptr_t*>(base + Offsets::Actor::registry);
			uint32_t entity = *reinterpret_cast<uint32_t*>(base + Offsets::Actor::entityId);
			if (!isValidPtr(registry) || entity == 0xFFFFFFFFu)
				return nullptr;
			uintptr_t storage = findStorageByHash(registry, hash);
			if (!storage || !isReadableRange(storage, Offsets::Entt::storagePayloadEnd))
				return nullptr;
			uintptr_t sparseBegin = *reinterpret_cast<uintptr_t*>(storage + Offsets::Entt::storageSparseBegin);
			uintptr_t sparseEnd = *reinterpret_cast<uintptr_t*>(storage + Offsets::Entt::storageSparseEnd);
			uintptr_t packedBegin = *reinterpret_cast<uintptr_t*>(storage + Offsets::Entt::storagePackedBegin);
			uintptr_t packedEnd = *reinterpret_cast<uintptr_t*>(storage + Offsets::Entt::storagePackedEnd);
			if (!isValidPtr(sparseBegin) || !isValidPtr(packedBegin) || sparseEnd <= sparseBegin || packedEnd <= packedBegin)
				return nullptr;
			uint32_t entIdx = entity & Offsets::Entt::entityMask;
			size_t sPage = entIdx / Offsets::Entt::sparsePageSize;
			size_t sOff = entIdx % Offsets::Entt::sparsePageSize;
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
			uintptr_t payloadBegin = *reinterpret_cast<uintptr_t*>(storage + Offsets::Entt::storagePayloadBegin);
			uintptr_t payloadEnd = *reinterpret_cast<uintptr_t*>(storage + Offsets::Entt::storagePayloadEnd);
			if (!isValidPtr(payloadBegin) || payloadEnd <= payloadBegin)
				return nullptr;
			size_t pPage = pos / Offsets::Entt::packedPageSize;
			size_t pOff = pos % Offsets::Entt::packedPageSize;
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

	inline bool hasFlag(const void* actor, uint32_t hash) {
		if (!actor || !isReadableRange(reinterpret_cast<uintptr_t>(actor), Offsets::Actor::entityId + sizeof(uint32_t)))
			return false;
		__try {
			uintptr_t base = reinterpret_cast<uintptr_t>(actor);
			uintptr_t registry = *reinterpret_cast<uintptr_t*>(base + Offsets::Actor::registry);
			uint32_t entity = *reinterpret_cast<uint32_t*>(base + Offsets::Actor::entityId);
			if (!isValidPtr(registry) || entity == 0xFFFFFFFFu)
				return false;
			uintptr_t storage = findStorageByHash(registry, hash);
			if (!storage || !isReadableRange(storage, Offsets::Entt::storagePackedEnd))
				return false;
			uintptr_t sparseBegin = *reinterpret_cast<uintptr_t*>(storage + 0x08);
			uintptr_t sparseEnd = *reinterpret_cast<uintptr_t*>(storage + 0x10);
			uintptr_t packedBegin = *reinterpret_cast<uintptr_t*>(storage + 0x20);
			uintptr_t packedEnd = *reinterpret_cast<uintptr_t*>(storage + 0x28);
			if (!isValidPtr(sparseBegin) || !isValidPtr(packedBegin) || sparseEnd <= sparseBegin || packedEnd <= packedBegin)
				return false;
			uint32_t entIdx = entity & 0x3FFFFu;
			size_t sPage = entIdx / 2048u;
			size_t sOff = entIdx % 2048u;
			size_t sparsePages = (sparseEnd - sparseBegin) >> 3;
			if (sPage >= sparsePages)
				return false;
			uintptr_t pagePtr = *reinterpret_cast<uintptr_t*>(sparseBegin + sPage * 8);
			if (!isValidPtr(pagePtr))
				return false;
			uint32_t denseVal = *reinterpret_cast<uint32_t*>(pagePtr + sOff * 4);
			uint32_t pos = denseVal & 0x3FFFFu;
			if (pos == 0x3FFFFu)
				return false;
			size_t packedCount = (packedEnd - packedBegin) >> 2;
			if (pos >= packedCount)
				return false;
			return *reinterpret_cast<uint32_t*>(packedBegin + pos * 4) == entity;
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			return false;
		}
	}

	template <typename T>
	inline T* tryGet(const void* actor, uint32_t hash) {
		return reinterpret_cast<T*>(getComponentPtrRaw(actor, hash, sizeof(T)));
	}
}
