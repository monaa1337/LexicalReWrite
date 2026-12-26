#include "Addresses.h"
#include "../Utils/MemoryUtil.h"

uintptr_t Addresses::ClientInstance_update = 0;
uintptr_t Addresses::ClientInstanceScreenModel_sendChatMessage = 0;
uintptr_t Addresses::Options_getGamma = 0;
uintptr_t Addresses::Options_getViewPerspective = 0;
uintptr_t Addresses::ScreenView_setUpAndRender = 0;
uintptr_t Addresses::BaseActorRenderContext_Constructor = 0;
uintptr_t Addresses::MobEquipmentPacket_MobEquipmentPacket = 0;
uintptr_t Addresses::ItemInHandRenderer_render = 0;
uintptr_t Addresses::ItemInHandRenderer_renderOffhandItem = 0;
uintptr_t Addresses::ItemRenderer_renderGuiItemNew = 0;
uintptr_t Addresses::Tessellator_begin = 0;
uintptr_t Addresses::Tessellator_vertex = 0;
uintptr_t Addresses::Tessellator_color = 0;
uintptr_t Addresses::MeshHelpers_renderMeshImmediately = 0;
uintptr_t Addresses::LevelRenderer_renderLevel = 0;
uintptr_t Addresses::LevelRendererPlayer_getFov = 0;
uintptr_t Addresses::LevelRendererPlayer_renderHitSelect = 0;
uintptr_t Addresses::try_getActorEquipmentComponent = 0;
uintptr_t Addresses::try_getActorHeadRotationComponent = 0;
uintptr_t Addresses::try_getActorTypeComponent = 0;
uintptr_t Addresses::try_getDimensionTypeComponent = 0;
uintptr_t Addresses::try_getMobBodyRotationComponent = 0;
uintptr_t Addresses::try_getMoveInputComponent = 0;
uintptr_t Addresses::try_getRenderPositionComponent = 0;
uintptr_t Addresses::try_getRuntimeIDComponent = 0;
uintptr_t Addresses::Actor_calculateAttackDamage = 0;
uintptr_t Addresses::Actor_getNameTag = 0;
uintptr_t Addresses::Actor_getEffect = 0;
uintptr_t Addresses::Actor_hasEffect = 0;
uintptr_t Addresses::Actor_setPos = 0;
uintptr_t Addresses::ActorCollision_hasHorizontalCollision = 0;
uintptr_t Addresses::ActorCollision_setOnGround = 0;
uintptr_t Addresses::GameMode_baseUseItem = 0;
uintptr_t Addresses::GameMode_getDestroyRate = 0;
uintptr_t Addresses::BlockSource_getSeenPercent = 0;
uintptr_t Addresses::MobEffectInstance_getDisplayName = 0;
uintptr_t Addresses::InventoryAction_Constructor = 0;
uintptr_t Addresses::InventoryTransaction_addAction = 0;
uintptr_t Addresses::InventoryTransactionManager_addAction = 0;
uintptr_t Addresses::ItemStackBase_CopyConstructor = 0;
uintptr_t Addresses::ItemStack_EMPTY_ITEM = 0;
uintptr_t Addresses::ItemStackBase_isBlock = 0;
uintptr_t Addresses::ItemStack_getDestroySpeed = 0;
uintptr_t Addresses::Item_getDamageValue = 0;
uintptr_t Addresses::NetworkItemStackDescriptor_Constructor = 0;
uintptr_t Addresses::MinecraftPackets_createPacket = 0;
uintptr_t Addresses::InventoryTransactionPacket_Constructor = 0;
uintptr_t Addresses::KeyPressFunc = 0;
uintptr_t Addresses::KeyUpFunc = 0;
uintptr_t Addresses::KeyMouseFunc = 0;
uintptr_t Addresses::AppPlatform_lockCursor = 0;
uintptr_t Addresses::AppPlatform_releaseCursor = 0;
uintptr_t Addresses::AppPlatform_setCursorShape = 0;
uintptr_t Addresses::ClientInstance_getRegion = 0;
uintptr_t Addresses::ClientInstance_getLocalPlayer = 0;
uintptr_t Addresses::Mob_setSprinting = 0;
uintptr_t Addresses::Mob_getItemUseDuration = 0;
uintptr_t Addresses::Player_displayClientMessage = 0;
uintptr_t Addresses::Level_getHitResult = 0;
uintptr_t Addresses::Level_getLiquidHitResult = 0;
uintptr_t Addresses::GetCameraComponent = 0;
uintptr_t Addresses::CauseHurtCamFunc = 0;
uintptr_t Addresses::MobEffectListPtr = 0;
uintptr_t Addresses::CameraClipCheck = 0;
uintptr_t Addresses::PacketSenderVTable = 0;
uintptr_t Addresses::BlockSourceVTable = 0;
uintptr_t Addresses::PlayerVTable = 0;
uintptr_t Addresses::GameModeVTable = 0;
uintptr_t Addresses::LevelVTable = 0;
uintptr_t Addresses::ItemStackVTable = 0;
uintptr_t Addresses::ComplexInventoryTransactionVTable = 0;
uintptr_t Addresses::bgfx_d3d12_flip = 0;

void Addresses::init() {
	ClientInstance_update = MemoryUtil::findSignature("55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 08 05 00 00 48 8D AC 24 ? ? ? ? 0F 29 B5 ? ? ? ? 48 C7 85 ? ? ? ? ? ? ? ? 45 89 C6 89 D3"); // ci upd
	ClientInstanceScreenModel_sendChatMessage = MemoryUtil::getFuncFromCall(MemoryUtil::findSignature("E8 ? ? ? ? 3C ? 75 ? 48 8B 8E ? ? ? ? 48 C7 45 ? ? ? ? ? 48 8B 01 48 8B 40 ? 48 8D 55 ? FF 15 ? ? ? ? 90 48 8B 4D"));
	Options_getGamma = MemoryUtil::findSignature("48 83 EC 38 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 ? 48 8B 01 48 8B 40 08 48 8D 54 24 ? 41 B8 32 00 00 00");
	Options_getViewPerspective = MemoryUtil::findSignature("48 83 EC 38 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 ? 48 8B 01 48 8B 40 08 48 8D 54 24 ? 41 B8 03 00 00 00");
	ScreenView_setUpAndRender = MemoryUtil::getFuncFromCall(MemoryUtil::findSignature("E8 ? ? ? ? 90 48 8B 4B ? 48 85 C9 74 ? 48 8B 01 48 8B 40 ? 48 89 FA FF 15 ? ? ? ? 90 48 8D 4D"));
	BaseActorRenderContext_Constructor = MemoryUtil::findSignature("55 41 57 41 56 56 57 53 48 83 EC ? 48 8D 6C 24 ? 48 C7 45 ? ? ? ? ? 4C 89 C6 48 89 D7 49 89 CF");
	ItemInHandRenderer_render = MemoryUtil::findSignature("55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC ? ? ? ? 48 8D AC 24 ? ? ? ? 44 0F 29 A5 ? ? ? ? 44 0F 29 9D ? ? ? ? 44 0F 29 95 ? ? ? ? 44 0F 29 8D ? ? ? ? 44 0F 29 85 ? ? ? ? 0F 29 BD ? ? ? ? 0F 29 B5 ? ? ? ? 48 C7 85 ? ? ? ? FE FF FF FF 44 88 8D");
	ItemInHandRenderer_renderOffhandItem = 0;
	ItemRenderer_renderGuiItemNew = MemoryUtil::getFuncFromCall(MemoryUtil::findSignature("E8 ? ? ? ? 90 48 8D 55 ? 4C 8D 85 ? ? ? ? 48 89 F1 E8 ? ? ? ? 90 80 BF"));
	Tessellator_begin = MemoryUtil::findSignature("56 57 55 53 48 83 EC ? 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 ? 80 B9 ? ? ? ? ? 0F 85 ? ? ? ? 48 89 CE 80 B9");
	Tessellator_vertex = MemoryUtil::findSignature("41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC ? 44 0F 29 4C 24 ? 44 0F 29 44 24 ? 0F 29 7C 24 ? 0F 29 74 24 ? 8B 81");
	Tessellator_color = MemoryUtil::findSignature("80 B9 ? ? ? ? ? 0F 85 ? ? ? ? F3 0F 10 05 ? ? ? ? F3 0F 59 C8"); // tess color
	MobEquipmentPacket_MobEquipmentPacket = MemoryUtil::findSignature("55 41 56 56 57 53 48 81 EC 90 00 00 00 48 8D AC 24 ? ? ? ? 48 C7 45 ? ? ? ? ? 44 89 CF"); // pkt builder
	MeshHelpers_renderMeshImmediately = MemoryUtil::findSignature("55 41 57 41 56 41 54 56 57 53 48 81 EC ? ? ? ? 48 8D AC 24 ? ? ? ? 48 C7 85 ? ? ? ? ? ? ? ? 80 BA ? ? ? ? ? 0F 85 ? ? ? ? 4C 89 CF");
	LevelRenderer_renderLevel = MemoryUtil::getFuncFromCall(MemoryUtil::findSignature("E8 ? ? ? ? 31 FF 48 8B 86 ? ? ? ? 48 85 C0 75"));
	LevelRendererPlayer_getFov = MemoryUtil::findSignature("56 57 53 48 83 EC ? 44 0F 29 44 24 50 0F 29 7C 24 40 0F 29 74 24 30 44 89 C3 0F 28 F1");
	LevelRendererPlayer_renderHitSelect = 0;
	try_getActorEquipmentComponent = 0;
	try_getActorHeadRotationComponent = 0;
	try_getActorTypeComponent = 0;
	try_getDimensionTypeComponent = 0;
	try_getMobBodyRotationComponent = 0;
	try_getMoveInputComponent = 0;
	try_getRenderPositionComponent = 0;
	try_getRuntimeIDComponent = 0;
	Actor_calculateAttackDamage = 0;
	Actor_getNameTag = MemoryUtil::findSignature("56 48 83 EC ? 48 8B 81 ? ? ? ? 48 85 C0 74 ? 8B 50 ? 48 8B 08 29 CA 81 E2 ? ? ? ? 48 8D 05");
	Actor_getEffect = MemoryUtil::findSignature("48 83 EC 28 8B 42 ? 48 8B 51"); // get effect
	Actor_hasEffect = 0;
	Actor_setPos = MemoryUtil::findSignature("56 57 48 83 EC 28 48 89 D6 48 89 CF 66 0F 6E 02"); // 1 Actor _setPos
	ActorCollision_hasHorizontalCollision = 0;
	ActorCollision_setOnGround = 0;
	GameMode_baseUseItem = 0;
	GameMode_getDestroyRate = 0;
	BlockSource_getSeenPercent = 0;
	MobEffectInstance_getDisplayName = 0;
	InventoryAction_Constructor = 0;
	InventoryTransaction_addAction = MemoryUtil::findSignature("55 41 57 41 56 41 54 56 57 53 48 81 EC 60 02 00 00 48 8D AC 24 ? ? ? ? 48 C7 85 ? ? ? ? ? ? ? ? 48 89 D7 48 89 CE 8B 02"); // tx addAction
	InventoryTransactionManager_addAction = 0;
	ItemStackBase_CopyConstructor = MemoryUtil::findSignature("55 56 57 48 81 EC 80 00 00 00 48 8D AC 24 ? ? ? ? 48 C7 45 ? ? ? ? ? 48 89 D6 48 8D 05 ? ? ? ? 48 89 01"); // copy ctor
	ItemStack_EMPTY_ITEM = (uintptr_t)MemoryUtil::getVtableFromSig("48 89 05 ? ? ? ? 0F B6 05 ? ? ? ? FE C8 3C FD 77 ? 48 8D 0D ? ? ? ?"); // empty item
	ItemStackBase_isBlock = 0;
	ItemStack_getDestroySpeed = 0;
	Item_getDamageValue = MemoryUtil::findSignature("56 57 48 83 EC ? 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 ? 48 8B 41 ? 48 85 C0 74 ? 48 83 38"); // ItemStackBase::getDamageValue
	NetworkItemStackDescriptor_Constructor = MemoryUtil::findSignature("55 56 57 53 48 83 EC 68 48 8D 6C 24 ? 48 C7 45 ? ? ? ? ? 48 89 D6 48 89 CB 0F B6 7A"); // NISD ctor
	MinecraftPackets_createPacket = MemoryUtil::findSignature("56 48 83 EC ? 48 89 CE 81 FA");
	InventoryTransactionPacket_Constructor = MemoryUtil::findSignature("55 56 57 53 48 81 EC B8 01 00 00 48 8D AC 24 ? ? ? ? 0F 29 B5 ? ? ? ? 48 C7 85 ? ? ? ? ? ? ? ? 48 89 CE"); // ITP ctor
	KeyPressFunc = MemoryUtil::findSignature("55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC ? ? ? ? 48 8D AC 24 ? ? ? ? 48 C7 45 30 FE FF FF FF 41 89 D4");
	KeyUpFunc = MemoryUtil::findSignature("55 41 57 41 56 41 55 41 54 56 57 53 48 83 EC ? 48 8D 6C 24 70 48 C7 45 00 FE FF FF FF 41 89 D7");
	KeyMouseFunc = MemoryUtil::findSignature("41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC ? 44 89 CF 44 89 C3 89 D5 48 89 CE 44 8B B4 24");
	AppPlatform_lockCursor = MemoryUtil::findSignature("56 57 53 48 83 EC ? 48 89 CE 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 58 80 B9 ? ? ? ? 00");
	AppPlatform_releaseCursor = MemoryUtil::findSignature("56 57 48 83 EC ? 48 89 CE B9 ? ? ? ? FF 15");
	AppPlatform_setCursorShape = MemoryUtil::findSignature("56 48 83 EC ? 89 D0 48 89 CE BA 00 7F 00 00");
	ClientInstance_getRegion = MemoryUtil::findSignature("56 57 48 83 EC ? 48 8D 91");
	ClientInstance_getLocalPlayer = MemoryUtil::findSignature("48 83 EC ? 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 40 48 8D 91");
	Mob_setSprinting = MemoryUtil::findSignature("56 53 48 83 EC ? 48 8B 81 ? ? ? ? 48 85 C0 0F 84");
	Mob_getItemUseDuration = MemoryUtil::findSignature("48 8B 51 10 8B 49 18 8B 42 50 4C 8B 42 48 44 29 C0 C1 E8 03 FF C8 25 EF 0A B9 05");
	Player_displayClientMessage = MemoryUtil::findSignature("55 56 57 53 48 83 EC ? 48 8D 6C 24 40 48 C7 45 00 FE FF FF FF 4C 89 CE 4C 89 C7 48 89 D3 48 8B 89");
	Level_getHitResult = MemoryUtil::findSignature("48 8B 81 ? ? ? ? C3 CC CC CC CC CC CC CC CC 55 56 57 53 48 83 EC ? 48 8D 6C 24 30 48 C7 45 00 FE FF FF FF 48 89 CE");
	Level_getLiquidHitResult = MemoryUtil::findSignature("B8 88 00 00 00 48 03 81 ? ? ? ? C3");
	GetCameraComponent = 0;
	CauseHurtCamFunc = MemoryUtil::findSignature("55 41 57 41 56 41 54 56 57 53 48 81 EC C0 00 00 00 48 8D AC 24 ? ? ? ? 48 C7 45 ? ? ? ? ? 48 89 CE 0F B6 CA"); // hurt cam
	MobEffectListPtr = (uintptr_t)MemoryUtil::getVtableFromSig("48 8D 15 ? ? ? ? 48 8B 0C CA 48 85 C9 74 ? 48 8B 11"); // effect tbl
	CameraClipCheck = 0;
	PacketSenderVTable = 0;
	BlockSourceVTable = 0;
	PlayerVTable = (uintptr_t)MemoryUtil::getVtableFromSig("48 8D 05 ? ? ? ? 48 89 07 66 0F EF C0 F3 0F 7F 87"); // Player vtable
	GameModeVTable = (uintptr_t)MemoryUtil::getVtableFromSig("48 8D 05 ? ? ? ? 48 89 01 48 89 51 08 48 C7 41 ? ? ? ? ? C7 41 ? ? ? ? ?"); // GameMode vt
	LevelVTable = (uintptr_t)MemoryUtil::getVtableFromSig("48 8D 05 ? ? ? ? 48 89 07 48 8D 05 ? ? ? ? 48 89 47 ? 48 8D 05 ? ? ? ? 48 89 BD");
	ItemStackVTable = (uintptr_t)MemoryUtil::getVtableFromSig("48 8D 05 ? ? ? ? 48 89 05 ? ? ? ? 0F B6 05 ? ? ? ? FE C8"); // ItemStack vt
	ComplexInventoryTransactionVTable = (uintptr_t)MemoryUtil::getVtableFromSig("48 8D 05 ? ? ? ? 48 89 01 48 83 C1 10 E8 ? ? ? ? 40 F6 C7 01 74 ? BA 68 00 00 00"); // CxInvTx vt
	bgfx_d3d12_flip = MemoryUtil::findSignature("41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC ? 48 83 B9 ? ? ? ? 00");
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
	auto printAddr = [](const char* name, uintptr_t addr) {
		printf("[SIG] %-42s : %s (0x%llX)\n", name, addr ? "OK" : "MISSING", static_cast<unsigned long long>(addr));
	};
	printAddr("ClientInstance_update", ClientInstance_update);
	printAddr("ClientInstanceScreenModel_sendChatMessage", ClientInstanceScreenModel_sendChatMessage);
	printAddr("ClientInstance_getLocalPlayer", ClientInstance_getLocalPlayer);
	printAddr("ClientInstance_getRegion", ClientInstance_getRegion);
	printAddr("Options_getGamma", Options_getGamma);
	printAddr("Options_getViewPerspective", Options_getViewPerspective);
	printAddr("ScreenView_setUpAndRender", ScreenView_setUpAndRender);
	printAddr("BaseActorRenderContext_Constructor", BaseActorRenderContext_Constructor);
	printAddr("ItemInHandRenderer_render", ItemInHandRenderer_render);
	printAddr("ItemInHandRenderer_renderOffhandItem", ItemInHandRenderer_renderOffhandItem);
	printAddr("ItemRenderer_renderGuiItemNew", ItemRenderer_renderGuiItemNew);
	printAddr("Tessellator_begin", Tessellator_begin);
	printAddr("Tessellator_vertex", Tessellator_vertex);
	printAddr("Tessellator_color", Tessellator_color);
	printAddr("MeshHelpers_renderMeshImmediately", MeshHelpers_renderMeshImmediately);
	printAddr("MobEquipmentPacket_MobEquipmentPacket", MobEquipmentPacket_MobEquipmentPacket);
	printAddr("LevelRenderer_renderLevel", LevelRenderer_renderLevel);
	printAddr("LevelRendererPlayer_getFov", LevelRendererPlayer_getFov);
	printAddr("LevelRendererPlayer_renderHitSelect", LevelRendererPlayer_renderHitSelect);
	printAddr("try_getActorEquipmentComponent", try_getActorEquipmentComponent);
	printAddr("try_getActorHeadRotationComponent", try_getActorHeadRotationComponent);
	printAddr("try_getActorTypeComponent", try_getActorTypeComponent);
	printAddr("try_getDimensionTypeComponent", try_getDimensionTypeComponent);
	printAddr("try_getMobBodyRotationComponent", try_getMobBodyRotationComponent);
	printAddr("try_getMoveInputComponent", try_getMoveInputComponent);
	printAddr("try_getRenderPositionComponent", try_getRenderPositionComponent);
	printAddr("try_getRuntimeIDComponent", try_getRuntimeIDComponent);
	printAddr("Actor_calculateAttackDamage", Actor_calculateAttackDamage);
	printAddr("Actor_getNameTag", Actor_getNameTag);
	printAddr("Actor_getEffect", Actor_getEffect);
	printAddr("Actor_hasEffect", Actor_hasEffect);
	printAddr("Actor_setPos", Actor_setPos);
	printAddr("ActorCollision_hasHorizontalCollision", ActorCollision_hasHorizontalCollision);
	printAddr("ActorCollision_setOnGround", ActorCollision_setOnGround);
	printAddr("GameMode_baseUseItem", GameMode_baseUseItem);
	printAddr("GameMode_getDestroyRate", GameMode_getDestroyRate);
	printAddr("BlockSource_getSeenPercent", BlockSource_getSeenPercent);
	printAddr("MobEffectInstance_getDisplayName", MobEffectInstance_getDisplayName);
	printAddr("InventoryAction_Constructor", InventoryAction_Constructor);
	printAddr("InventoryTransaction_addAction", InventoryTransaction_addAction);
	printAddr("InventoryTransactionManager_addAction", InventoryTransactionManager_addAction);
	printAddr("ItemStackBase_CopyConstructor", ItemStackBase_CopyConstructor);
	printAddr("ItemStack_EMPTY_ITEM", ItemStack_EMPTY_ITEM);
	printAddr("ItemStackBase_isBlock", ItemStackBase_isBlock);
	printAddr("ItemStack_getDestroySpeed", ItemStack_getDestroySpeed);
	printAddr("Item_getDamageValue", Item_getDamageValue);
	printAddr("NetworkItemStackDescriptor_Constructor", NetworkItemStackDescriptor_Constructor);
	printAddr("MinecraftPackets_createPacket", MinecraftPackets_createPacket);
	printAddr("InventoryTransactionPacket_Constructor", InventoryTransactionPacket_Constructor);
	printAddr("KeyPressFunc", KeyPressFunc);
	printAddr("KeyUpFunc", KeyUpFunc);
	printAddr("KeyMouseFunc", KeyMouseFunc);
	printAddr("AppPlatform_lockCursor", AppPlatform_lockCursor);
	printAddr("AppPlatform_releaseCursor", AppPlatform_releaseCursor);
	printAddr("AppPlatform_setCursorShape", AppPlatform_setCursorShape);
	printAddr("Mob_setSprinting", Mob_setSprinting);
	printAddr("Mob_getItemUseDuration", Mob_getItemUseDuration);
	printAddr("Player_displayClientMessage", Player_displayClientMessage);
	printAddr("Level_getHitResult", Level_getHitResult);
	printAddr("Level_getLiquidHitResult", Level_getLiquidHitResult);
	printAddr("GetCameraComponent", GetCameraComponent);
	printAddr("CauseHurtCamFunc", CauseHurtCamFunc);
	printAddr("MobEffectListPtr", MobEffectListPtr);
	printAddr("CameraClipCheck", CameraClipCheck);
	printAddr("PacketSenderVTable", PacketSenderVTable);
	printAddr("BlockSourceVTable", BlockSourceVTable);
	printAddr("PlayerVTable", PlayerVTable);
	printAddr("GameModeVTable", GameModeVTable);
	printAddr("LevelVTable", LevelVTable);
	printAddr("ItemStackVTable", ItemStackVTable);
	printAddr("ComplexInventoryTransactionVTable", ComplexInventoryTransactionVTable);
	printAddr("bgfx_d3d12_flip", bgfx_d3d12_flip);
	fflush(stdout);
#endif
}
