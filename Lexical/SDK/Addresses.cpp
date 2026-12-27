#include "Addresses.h"
#include "Signatures.hpp"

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
uintptr_t Addresses::Actor_attack = 0;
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
	using namespace Signatures;
	const SignatureEntry table[] = {
		{ "ClientInstance_update", Patterns::ClientInstance_update, ResolveMode::Direct, &ClientInstance_update },
		{ "ClientInstanceScreenModel_sendChatMessage", Patterns::ClientInstanceScreenModel_sendChatMessage, ResolveMode::CallTarget, &ClientInstanceScreenModel_sendChatMessage },
		{ "ClientInstance_getLocalPlayer", Patterns::ClientInstance_getLocalPlayer, ResolveMode::Direct, &ClientInstance_getLocalPlayer },
		{ "ClientInstance_getRegion", Patterns::ClientInstance_getRegion, ResolveMode::Direct, &ClientInstance_getRegion },
		{ "Options_getGamma", Patterns::Options_getGamma, ResolveMode::Direct, &Options_getGamma },
		{ "Options_getViewPerspective", Patterns::Options_getViewPerspective, ResolveMode::Direct, &Options_getViewPerspective },
		{ "ScreenView_setUpAndRender", Patterns::ScreenView_setUpAndRender, ResolveMode::CallTarget, &ScreenView_setUpAndRender },
		{ "BaseActorRenderContext_Constructor", Patterns::BaseActorRenderContext_Constructor, ResolveMode::Direct, &BaseActorRenderContext_Constructor },
		{ "ItemInHandRenderer_render", Patterns::ItemInHandRenderer_render, ResolveMode::Direct, &ItemInHandRenderer_render },
		{ "ItemInHandRenderer_renderOffhandItem", "", ResolveMode::Direct, &ItemInHandRenderer_renderOffhandItem },
		{ "ItemRenderer_renderGuiItemNew", Patterns::ItemRenderer_renderGuiItemNew, ResolveMode::CallTarget, &ItemRenderer_renderGuiItemNew },
		{ "Tessellator_begin", Patterns::Tessellator_begin, ResolveMode::Direct, &Tessellator_begin },
		{ "Tessellator_vertex", Patterns::Tessellator_vertex, ResolveMode::Direct, &Tessellator_vertex },
		{ "Tessellator_color", Patterns::Tessellator_color, ResolveMode::Direct, &Tessellator_color },
		{ "MeshHelpers_renderMeshImmediately", Patterns::MeshHelpers_renderMeshImmediately, ResolveMode::Direct, &MeshHelpers_renderMeshImmediately },
		{ "MobEquipmentPacket_MobEquipmentPacket", Patterns::MobEquipmentPacket_MobEquipmentPacket, ResolveMode::Direct, &MobEquipmentPacket_MobEquipmentPacket },
		{ "LevelRenderer_renderLevel", Patterns::LevelRenderer_renderLevel, ResolveMode::CallTarget, &LevelRenderer_renderLevel },
		{ "LevelRendererPlayer_getFov", Patterns::LevelRendererPlayer_getFov, ResolveMode::Direct, &LevelRendererPlayer_getFov },
		{ "LevelRendererPlayer_renderHitSelect", Patterns::LevelRendererPlayer_renderHitSelect, ResolveMode::Direct, &LevelRendererPlayer_renderHitSelect },
		{ "Actor_calculateAttackDamage", "", ResolveMode::Direct, &Actor_calculateAttackDamage },
		{ "Actor_attack", Patterns::Actor_attack, ResolveMode::Direct, &Actor_attack },
		{ "Actor_getNameTag", Patterns::Actor_getNameTag, ResolveMode::Direct, &Actor_getNameTag },
		{ "Actor_getEffect", Patterns::Actor_getEffect, ResolveMode::Direct, &Actor_getEffect },
		{ "Actor_hasEffect", "", ResolveMode::Direct, &Actor_hasEffect },
		{ "Actor_setPos", Patterns::Actor_setPos, ResolveMode::Direct, &Actor_setPos },
		{ "ActorCollision_hasHorizontalCollision", "", ResolveMode::Direct, &ActorCollision_hasHorizontalCollision },
		{ "ActorCollision_setOnGround", "", ResolveMode::Direct, &ActorCollision_setOnGround },
		{ "GameMode_baseUseItem", "", ResolveMode::Direct, &GameMode_baseUseItem },
		{ "GameMode_getDestroyRate", "", ResolveMode::Direct, &GameMode_getDestroyRate },
		{ "BlockSource_getSeenPercent", "", ResolveMode::Direct, &BlockSource_getSeenPercent },
		{ "MobEffectInstance_getDisplayName", "", ResolveMode::Direct, &MobEffectInstance_getDisplayName },
		{ "InventoryAction_Constructor", "", ResolveMode::Direct, &InventoryAction_Constructor },
		{ "InventoryTransaction_addAction", Patterns::InventoryTransaction_addAction, ResolveMode::Direct, &InventoryTransaction_addAction },
		{ "InventoryTransactionManager_addAction", "", ResolveMode::Direct, &InventoryTransactionManager_addAction },
		{ "ItemStackBase_CopyConstructor", Patterns::ItemStackBase_CopyConstructor, ResolveMode::Direct, &ItemStackBase_CopyConstructor },
		{ "ItemStack_EMPTY_ITEM", Patterns::ItemStack_EMPTY_ITEM, ResolveMode::RipPointer, &ItemStack_EMPTY_ITEM },
		{ "ItemStackBase_isBlock", "", ResolveMode::Direct, &ItemStackBase_isBlock },
		{ "ItemStack_getDestroySpeed", "", ResolveMode::Direct, &ItemStack_getDestroySpeed },
		{ "Item_getDamageValue", Patterns::Item_getDamageValue, ResolveMode::Direct, &Item_getDamageValue },
		{ "NetworkItemStackDescriptor_Constructor", Patterns::NetworkItemStackDescriptor_Constructor, ResolveMode::Direct, &NetworkItemStackDescriptor_Constructor },
		{ "MinecraftPackets_createPacket", Patterns::MinecraftPackets_createPacket, ResolveMode::Direct, &MinecraftPackets_createPacket },
		{ "InventoryTransactionPacket_Constructor", Patterns::InventoryTransactionPacket_Constructor, ResolveMode::Direct, &InventoryTransactionPacket_Constructor },
		{ "KeyPressFunc", Patterns::KeyPressFunc, ResolveMode::Direct, &KeyPressFunc },
		{ "KeyUpFunc", Patterns::KeyUpFunc, ResolveMode::Direct, &KeyUpFunc },
		{ "KeyMouseFunc", Patterns::KeyMouseFunc, ResolveMode::Direct, &KeyMouseFunc },
		{ "AppPlatform_lockCursor", Patterns::AppPlatform_lockCursor, ResolveMode::Direct, &AppPlatform_lockCursor },
		{ "AppPlatform_releaseCursor", Patterns::AppPlatform_releaseCursor, ResolveMode::Direct, &AppPlatform_releaseCursor },
		{ "AppPlatform_setCursorShape", Patterns::AppPlatform_setCursorShape, ResolveMode::Direct, &AppPlatform_setCursorShape },
		{ "Mob_setSprinting", Patterns::Mob_setSprinting, ResolveMode::Direct, &Mob_setSprinting },
		{ "Mob_getItemUseDuration", Patterns::Mob_getItemUseDuration, ResolveMode::Direct, &Mob_getItemUseDuration },
		{ "Player_displayClientMessage", Patterns::Player_displayClientMessage, ResolveMode::Direct, &Player_displayClientMessage },
		{ "Level_getHitResult", Patterns::Level_getHitResult, ResolveMode::Direct, &Level_getHitResult },
		{ "Level_getLiquidHitResult", Patterns::Level_getLiquidHitResult, ResolveMode::Direct, &Level_getLiquidHitResult },
		{ "GetCameraComponent", "", ResolveMode::Direct, &GetCameraComponent },
		{ "CauseHurtCamFunc", Patterns::CauseHurtCamFunc, ResolveMode::Direct, &CauseHurtCamFunc },
		{ "MobEffectListPtr", Patterns::MobEffectListPtr, ResolveMode::RipPointer, &MobEffectListPtr },
		{ "CameraClipCheck", "", ResolveMode::Direct, &CameraClipCheck },
		{ "PacketSenderVTable", "", ResolveMode::Direct, &PacketSenderVTable },
		{ "BlockSourceVTable", "", ResolveMode::Direct, &BlockSourceVTable },
		{ "PlayerVTable", Patterns::PlayerVTable, ResolveMode::RipPointer, &PlayerVTable },
		{ "GameModeVTable", Patterns::GameModeVTable, ResolveMode::RipPointer, &GameModeVTable },
		{ "LevelVTable", Patterns::LevelVTable, ResolveMode::RipPointer, &LevelVTable },
		{ "ItemStackVTable", Patterns::ItemStackVTable, ResolveMode::RipPointer, &ItemStackVTable },
		{ "ComplexInventoryTransactionVTable", Patterns::ComplexInventoryTransactionVTable, ResolveMode::RipPointer, &ComplexInventoryTransactionVTable },
		{ "bgfx_d3d12_flip", Patterns::bgfx_d3d12_flip, ResolveMode::Direct, &bgfx_d3d12_flip }
	};
	validateAndPopulate(table, sizeof(table) / sizeof(table[0]), "lexical_sig_report.log");
}
