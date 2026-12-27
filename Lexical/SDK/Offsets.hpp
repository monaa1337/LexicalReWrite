#pragma once
#include <cstdint>
#include <cstddef>

namespace Offsets {
	inline constexpr const char* TargetVersion = "1.26.70.3";

	namespace ClientInstance {
		inline constexpr uintptr_t mcGame = 0xC8;
		inline constexpr uintptr_t minecraft = 0xD0;
		inline constexpr uintptr_t levelRenderer = 0x1F0;
		inline constexpr uintptr_t packetSender = 0x200;
		inline constexpr uintptr_t localPlayerWeakRef = 0x278;
		inline constexpr uintptr_t badRefDef = 0x330;
		inline constexpr uintptr_t hmdState = 0x5A8;
		inline constexpr uintptr_t guiData = 0x668;
		inline constexpr uintptr_t fovX = 0x6F0;
		inline constexpr uintptr_t fovY = 0x704;

		inline constexpr unsigned int vtGetRegion = 0x0C;
		inline constexpr unsigned int vtGetLocalPlayer = 0x0D;
		inline constexpr unsigned int vtGetPacketSender = 264;
		inline constexpr unsigned int vtGrabCursor = 280;
		inline constexpr unsigned int vtReleaseCursor = 281;
		inline constexpr unsigned int vtGetGuiData = 0x13A;
		inline constexpr unsigned int vtPlayUI = 338;
	}

	namespace GuiData {
		inline constexpr uintptr_t windowSizeReal = 0x30;
		inline constexpr uintptr_t windowSizeReal2 = 0x38;
		inline constexpr uintptr_t windowSizeScaled = 0x40;
		inline constexpr uintptr_t guiScale1 = 0x48;
		inline constexpr uintptr_t guiScale2 = 0x50;
		inline constexpr uintptr_t messageVector = 0x178;
	}

	namespace Level {
		inline constexpr uintptr_t hitResult = 0x1E8;
		inline constexpr uintptr_t liquidHitResultAdd = 0x88;
		inline constexpr uintptr_t packetSender = 0x248;
		inline constexpr uintptr_t playerMap = 0x1BC8;

		inline constexpr unsigned int vtGetPacketSender = 281;
		inline constexpr unsigned int vtIsClientSide = 0x13E;
		inline constexpr unsigned int vtGetRuntimeActorList = 0x145;
		inline constexpr unsigned int vtGetHitResult = 0x14F;
		inline constexpr unsigned int vtGetLiquidHitResult = 0x150;
	}

	namespace Dimension {
		inline constexpr uintptr_t blockSource = 0xF0;
		inline constexpr unsigned int vtGetBlockSource = 13;
	}

	namespace LevelRenderer {
		inline constexpr uintptr_t levelRendererPlayer = 0x488;
	}

	namespace LevelRendererPlayer {
		inline constexpr uintptr_t origin = 0x660;
		inline constexpr uintptr_t realOrigin = 0x660;
		inline constexpr uintptr_t fovX = 0xF58;
		inline constexpr uintptr_t fovY = 0xF6C;
	}

	namespace ScreenContext {
		inline constexpr uintptr_t camera = 0x18;
		inline constexpr uintptr_t currentShaderColor = 0x30;
		inline constexpr uintptr_t tessellator = 0xB0;
	}

	namespace ViewMatrix {
		inline constexpr uintptr_t clientBadRefDef = 0x330;
		inline constexpr size_t matrixElementCount = 16;
	}

	namespace Actor {
		inline constexpr uintptr_t entityContext = 0x08;
		inline constexpr uintptr_t registry = 0x10;
		inline constexpr uintptr_t entityId = 0x18;
		inline constexpr uintptr_t dimensionWeakPtr = 0x1F0;
		inline constexpr uintptr_t level = 0x200;
		inline constexpr uintptr_t stateVector = 0x248;
		inline constexpr uintptr_t commandPermissionPtr = 0x450;

		inline constexpr unsigned int vtIsInvisible = 0x1F;
		inline constexpr unsigned int vtGetCommandPermissionLevel = 0x66;
		inline constexpr unsigned int vtSwing = 0x6D;
		inline constexpr unsigned int vtSetSprinting = 0x8E;
		inline constexpr unsigned int vtGetItemUseDuration = 0x95;
	}

	namespace Player {
		inline constexpr uintptr_t supplies = 0x5F8;
		inline constexpr uintptr_t transactionManager = 0xE98;
		inline constexpr uintptr_t gameMode = 0xEC8;

		inline constexpr unsigned int vtPlayEmote = 70;
		inline constexpr unsigned int vtSetSprinting = 0x8E;
		inline constexpr unsigned int vtGetItemUseDuration = 0x95;
		inline constexpr unsigned int vtDisplayClientMessage = 0xC6;
		inline constexpr unsigned int vtGetXuid = 0xE7;
	}

	namespace PlayerInventory {
		inline constexpr uintptr_t selectedSlot = 0x10;
		inline constexpr uintptr_t container = 0xB8;
	}

	namespace Container {
		inline constexpr uintptr_t itemsBegin = 0x198;
		inline constexpr uintptr_t itemsEnd = 0x1A0;
		inline constexpr size_t itemStride = 0x98;

		inline constexpr unsigned int vtGetItem = 7;
		inline constexpr unsigned int vtSetItem = 13;
		inline constexpr unsigned int vtRemoveItem = 14;
		inline constexpr unsigned int vtGetContainerSize = 20;
		inline constexpr unsigned int vtSwapSlots = 45;
	}

	namespace GameMode {
		inline constexpr uintptr_t player = 0x08;
		inline constexpr uintptr_t lastBreakPos = 0x10;
		inline constexpr uintptr_t lastBreakFace = 0x1C;
		inline constexpr uintptr_t lastDestroyProgress = 0x20;
		inline constexpr uintptr_t destroyProgress = 0x24;

		inline constexpr unsigned int vtStartDestroyBlock = 1;
		inline constexpr unsigned int vtDestroyBlock = 2;
		inline constexpr unsigned int vtContinueDestroyBlock = 3;
		inline constexpr unsigned int vtStopDestroyBlock = 4;
		inline constexpr unsigned int vtStartBuildBlock = 5;
		inline constexpr unsigned int vtBuildBlock = 6;
		inline constexpr unsigned int vtContinueBuildBlock = 7;
		inline constexpr unsigned int vtStopBuildBlock = 8;
		inline constexpr unsigned int vtTick = 9;
		inline constexpr unsigned int vtGetPickRange = 10;
		inline constexpr unsigned int vtUseItem = 11;
		inline constexpr unsigned int vtUseItemOn = 12;
		inline constexpr unsigned int vtInteract = 13;
		inline constexpr unsigned int vtAttack = 14;
		inline constexpr unsigned int vtReleaseUsingItem = 15;
	}

	namespace StateVectorComponent {
		inline constexpr uintptr_t pos = 0x00;
		inline constexpr uintptr_t oldPos = 0x0C;
		inline constexpr uintptr_t velocity = 0x18;
	}

	namespace AABBShapeComponent {
		inline constexpr uintptr_t aabb = 0x00;
		inline constexpr uintptr_t lower = 0x00;
		inline constexpr uintptr_t upper = 0x0C;
		inline constexpr uintptr_t size = 0x18;
	}

	namespace Entt {
		inline constexpr uintptr_t registryBuckets = 0x48;
		inline constexpr uintptr_t registryBucketsEnd = 0x50;
		inline constexpr uintptr_t registryPacked = 0x68;
		inline constexpr uintptr_t registryPackedEnd = 0x70;
		inline constexpr uintptr_t storageSparseBegin = 0x08;
		inline constexpr uintptr_t storageSparseEnd = 0x10;
		inline constexpr uintptr_t storagePackedBegin = 0x20;
		inline constexpr uintptr_t storagePackedEnd = 0x28;
		inline constexpr uintptr_t storagePayloadBegin = 0x50;
		inline constexpr uintptr_t storagePayloadEnd = 0x58;
		inline constexpr uint32_t sparsePageSize = 2048u;
		inline constexpr uint32_t packedPageSize = 128u;
		inline constexpr uint32_t entityMask = 0x3FFFFu;

		inline constexpr uint32_t HashAABBShape = 0xbac1b3cf;
		inline constexpr uint32_t HashActorEquipment = 0xb06141a9;
		inline constexpr uint32_t HashActorHeadRotation = 0xbabe7211;
		inline constexpr uint32_t HashActorRotation = 0x75df36b7;
		inline constexpr uint32_t HashActorType = 0x4f6ba419;
		inline constexpr uint32_t HashDimensionType = 0xaf993816;
		inline constexpr uint32_t HashHorizontalCollision = 0xd5ee0bd8;
		inline constexpr uint32_t HashMaxAutoStep = 0x9aae5d7f;
		inline constexpr uint32_t HashMobBodyRotation = 0xd7f64bba;
		inline constexpr uint32_t HashMobEffects = 0xe6a1b550;
		inline constexpr uint32_t HashMobHurtTime = 0xd7a3585c;
		inline constexpr uint32_t HashMoveInput = 0x18b1887;
		inline constexpr uint32_t HashOnGround = 0xc29078a0;
		inline constexpr uint32_t HashRenderPosition = 0xe53c7221;
		inline constexpr uint32_t HashRuntimeID = 0xfc0dbbb5;
		inline constexpr uint32_t HashStateVector = 0x1b5d5238;
	}

	namespace Packets {
		namespace TextPacket {
			inline constexpr uintptr_t type = 0x30;
			inline constexpr uintptr_t author = 0x38;
			inline constexpr uintptr_t message = 0x58;
			inline constexpr uintptr_t filteredMessage = 0x78;
			inline constexpr uintptr_t unknown = 0x98;
			inline constexpr uintptr_t params = 0xA0;
			inline constexpr uintptr_t localize = 0xB8;
			inline constexpr uintptr_t xuid = 0xC0;
			inline constexpr uintptr_t platformId = 0xE0;
		}

		namespace PlayerAuthInputPacket {
			inline constexpr uintptr_t rotation = 0x30;
			inline constexpr uintptr_t position = 0x38;
			inline constexpr uintptr_t headYaw = 0x44;
			inline constexpr uintptr_t posDelta = 0x48;
			inline constexpr uintptr_t inputData = 0x78;
			inline constexpr uintptr_t inputMode = 0x80;
			inline constexpr uintptr_t playMode = 0x84;
			inline constexpr uintptr_t ticksAlive = 0x90;
		}

		namespace InventoryTransactionPacket {
			inline constexpr uintptr_t transaction = 0x58;
			inline constexpr uintptr_t isClientSide = 0x60;
		}

		namespace SetEntityMotionPacket {
			inline constexpr uintptr_t runtimeId = 0x30;
			inline constexpr uintptr_t motion = 0x38;
		}

		namespace ActorEventPacket {
			inline constexpr uintptr_t runtimeId = 0x30;
			inline constexpr uintptr_t eventId = 0x38;
			inline constexpr uintptr_t data = 0x3C;
		}
	}

	namespace Options {
		inline constexpr uintptr_t optionArray = 0x20;
		inline constexpr int count = 837;
		inline constexpr uintptr_t impl = 0x08;
		inline constexpr uintptr_t boolValue = 0x10;
		inline constexpr uintptr_t floatValue = 0x18;
		inline constexpr uintptr_t intValue = 0x18;
		inline constexpr uintptr_t implSaveTag = 0x1A8;
		inline constexpr uintptr_t implId = 0x1CC;
		inline constexpr uintptr_t implOverride = 0x238;
	}

	namespace Bgfx {
		inline constexpr uintptr_t swapChain = 0x2D8;
		inline constexpr uintptr_t d3d12Device = 0x400;
		inline constexpr uintptr_t cmdQueue = 0xCC9268;
	}

	namespace Minecraft {
		inline constexpr uintptr_t simTimer = 0xD8;
		inline constexpr uintptr_t renderTimer = 0xE0;
		inline constexpr float defaultTps = 20.0f;
	}
}
