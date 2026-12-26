#pragma once
#include "../../Libs/entt/entt/entt.hpp"

#include "Attribute/Attribute.h"
#include "Attribute/BaseAttributeMap.h"
#include "../../Utils/MemoryUtil.h"
#include "Effect/MobEffect.h"
#include "Effect/MobEffectInstance.h"
#include "Item/ItemStack.h"
#include "Level/Level.h"

#include "ActorFlags.h"

#include "Components/AABBShapeComponent.h"
#include "Components/ActorEquipmentComponent.h"
#include "Components/MobHurtTimeComponent.h"
#include "Components/ActorHeadRotationComponent.h"
#include "Components/ActorRotationComponent.h"
#include "Components/ActorTypeComponent.h"
#include "Components/AttributesComponent.h"
#include "Components/AnimationComponent.h"
#include "Components/DimensionTypeComponent.h"
#include "Components/MobBodyRotationComponent.h"
#include "Components/FlagComponent.h"
#include "Components/MoveInputComponent.h"
#include "Components/RenderPositionComponent.h"
#include "Components/RuntimeIDComponent.h"
#include "Components/StateVectorComponent.h"
#include "Components/FallDistanceComponent.h"
#include "Components/MaxAutoStepComponent.h"

#include "EntityIdTraits.h"
#include "EntityID.h"
#include "EntityContext.h"
#include "EnttLookup.h"

class Actor {
public:
    CLASS_MEMBER(Level*, level, 0x200);
    CLASS_MEMBER(StateVectorComponent*, stateVector, 0x248);
    CLASS_MEMBER(AABBShapeComponent*, aabbShape, 0x298);
    CLASS_MEMBER(ActorRotationComponent*, rotation, 0x2A0);
    CLASS_MEMBER(bool, isDestroying, 0x19F0);
public:
    Vec3<float> getHumanPos() {
        Vec3<float> targetPos = this->getEyePos();

        if (this->getActorTypeComponent()->id == 319) {
            return Vec3<float>(
                targetPos.x - 0.f,
                targetPos.y - 1.6f,
                targetPos.z - 0.f
            );
        }
        return targetPos;
    }


    template <typename T>
    T* getComponent() {
        return const_cast<T*>(getEntityContext()->getRegistry().try_get<T>(getEntityContext()->mEntity));
    }

    template <typename T>
    bool hasComponent() {
        return getEntityContext()->getRegistry().all_of<T>(getEntityContext()->mEntity);
    }

    template <typename T>
    void getOrEmplaceComponent() {
        return getEntityContext()->getRegistry().get_or_emplace<T>(getEntityContext()->mEntity);
    }

    template <typename T>
    void removeComponent() {
        getEntityContext()->getRegistry().remove<T>(getEntityContext()->mEntity);
    }


    ActorEquipmentComponent* getActorEquipmentComponent() {
        using func_t = ActorEquipmentComponent*(__cdecl*)(__int64, __int64);
        func_t Func = (func_t)(Addresses::try_getActorEquipmentComponent);
        if (!Func)
            return nullptr;
        __int64 a1 = *(__int64*)((__int64)this + 0x10);
        __int64 a2 = (__int64)&(*(__int64*)((__int64)this + 0x18));
        return Func(a1, a2);
    }

    ActorHeadRotationComponent* getActorHeadRotationComponent() {
        using func_t = ActorHeadRotationComponent * (__cdecl*)(__int64, __int64);
        func_t Func = (func_t)(Addresses::try_getActorHeadRotationComponent);
        if (!Func)
            return nullptr;
        __int64 a1 = *(__int64*)((__int64)this + 0x10);
        __int64 a2 = (__int64)&(*(__int64*)((__int64)this + 0x18));
        return Func(a1, a2);
    }

    ActorTypeComponent* getActorTypeComponent() {
        ActorTypeComponent* comp = EnttLookup::tryGet<ActorTypeComponent>(this, EnttLookup::HASH_ACTOR_TYPE);
        if (comp)
            return comp;
        using func_t = ActorTypeComponent*(__cdecl*)(__int64, __int64);
        func_t Func = (func_t)(Addresses::try_getActorTypeComponent);
        if (!Func)
            return nullptr;
        __int64 a1 = *(__int64*)((__int64)this + 0x10);
        __int64 a2 = (__int64)&(*(__int64*)((__int64)this + 0x18));
        return Func(a1, a2);
    }

    DimensionTypeComponent* getDimensionTypeComponent() {
        using func_t = DimensionTypeComponent*(__cdecl*)(__int64, __int64);
        func_t Func = (func_t)(Addresses::try_getDimensionTypeComponent);
        if (!Func)
            return nullptr;
        __int64 a1 = *(__int64*)((__int64)this + 0x10);
        __int64 a2 = (__int64)&(*(__int64*)((__int64)this + 0x18));
        return Func(a1, a2);
    }

    MobBodyRotationComponent* getMobBodyRotationComponent() {
        using func_t = MobBodyRotationComponent*(__cdecl*)(__int64, __int64);
        func_t Func = (func_t)(Addresses::try_getMobBodyRotationComponent);
        if (!Func)
            return nullptr;
        __int64 a1 = *(__int64*)((__int64)this + 0x10);
        __int64 a2 = (__int64)&(*(__int64*)((__int64)this + 0x18));
        return Func(a1, a2);
    }

    MoveInputComponent* getMoveInputHandler() {
        return getComponent<MoveInputComponent>();
    }

    RenderPositionComponent* getRenderPositionComponent() {
        RenderPositionComponent* comp = EnttLookup::tryGet<RenderPositionComponent>(this, EnttLookup::HASH_RENDER_POSITION);
        if (comp)
            return comp;
        using func_t = RenderPositionComponent*(__cdecl*)(__int64, __int64);
        func_t Func = (func_t)(Addresses::try_getRenderPositionComponent);
        if (!Func)
            return nullptr;
        __int64 a1 = *(__int64*)((__int64)this + 0x10);
        __int64 a2 = (__int64)&(*(__int64*)((__int64)this + 0x18));
        return Func(a1, a2);
    }

    StateVectorComponent* getStateVectorComponent() {
        return EnttLookup::tryGet<StateVectorComponent>(this, EnttLookup::HASH_STATE_VECTOR);
    }

    AABBShapeComponent* getAABBShapeComponent() {
        return EnttLookup::tryGet<AABBShapeComponent>(this, EnttLookup::HASH_AABB_SHAPE);
    }

    ActorRotationComponent* getActorRotationComponent() {
        return EnttLookup::tryGet<ActorRotationComponent>(this, EnttLookup::HASH_ACTOR_ROTATION);
    }

    RuntimeIDComponent* getRuntimeIDComponent() {
        using func_t = RuntimeIDComponent*(__cdecl*)(__int64, __int64);
        func_t Func = (func_t)(Addresses::try_getRuntimeIDComponent);
        if (!Func)
            return nullptr;
        __int64 a1 = *(__int64*)((__int64)this + 0x10);
        __int64 a2 = (__int64)&(*(__int64*)((__int64)this + 0x18));
        return Func(a1, a2);
    }

    void setInvisible(bool invisible) {
        uintptr_t SetInvisableFunc = MemoryUtil::findSignature("48 89 74 24 ? 57 48 83 EC 50 48 8B 01 0F B6 F2 48 8B F9 48 8B 80 ? ? ? ? FF 15 ? ? ? ? 40 3A C6");
        if (!SetInvisableFunc)
            return;
        auto setInvis = reinterpret_cast<void(__thiscall*)(Actor*, bool)>(SetInvisableFunc);
        return setInvis(this, invisible);
    }

    static bool tryReadPos(Actor* a, Vec3<float>& outPos) {
        if (!a || reinterpret_cast<uintptr_t>(a) < 0x10000)
            return false;
        StateVectorComponent* sv = EnttLookup::tryGet<StateVectorComponent>(a, EnttLookup::HASH_STATE_VECTOR);
        if (!sv)
            return false;
        __try {
            outPos = sv->pos;
            return true;
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            return false;
        }
    }

    Vec3<float> getPos() {
        Vec3<float> p(0.f, 0.f, 0.f);
        tryReadPos(this, p);
        return p;
    }

    Vec3<float> getEyePos() {
        RenderPositionComponent* rpc = getRenderPositionComponent();
        if (!rpc)
            return getPos().add2(0.f, 1.62f, 0.f);
        return rpc->eyePos;
    }

    float calculateAttackDamage(Actor* target) {
        using func_t = float(__thiscall*)(Actor*, Actor*);
        func_t Func = (func_t)Addresses::Actor_calculateAttackDamage;
        if (!Func)
            return 0.f;
        return Func(this, target);
    }

   /* std::string* getNametag() {
        static void* signature;

        if (signature == NULL) {
            signature = Memory::findSig(xorstr_("48 83 EC ? 48 8B 81 ? ? ? ? 48 85 C0 74 3B 48 8B 08 BA ? ? ? ? 48 8B 40 ? 48 2B C1 48 C1 F8 ? 66 3B D0 73 17"));
        }
        //void* signature = Memory::findSig("48 83 EC ? 48 8B 81 ? ? ? ? 48 85 C0 74 3B 48 8B 08 BA ? ? ? ? 48 8B 40 ? 48 2B C1 48 C1 F8 ? 66 3B D0 73 17");

        auto getNameTag = reinterpret_cast<std::string * (__thiscall*)(Actor*)>(signature); // NameTags signature address
        return getNameTag(this); // Return FunctionCall as Actor
    }
*/
    std::string* getNameTag() {
        using func_t = std::string*(__thiscall*)(Actor*);
        func_t Func = (func_t)Addresses::Actor_getNameTag;
        if (!Func)
            return nullptr;
        return Func(this);
    }
    void setIsOnGround(bool state) {
        if (state) { getOrEmplaceComponent<OnGroundFlagComponent>(); }
        else { removeComponent<OnGroundFlagComponent>(); }
    };

    ItemStack* getOffhandSlot() {
        ActorEquipmentComponent* actorEquipmentComponent = getActorEquipmentComponent();
        if (actorEquipmentComponent == nullptr)
            return nullptr;

        SimpleContainer* offhandContainer = actorEquipmentComponent->offhandContainer;

        return (ItemStack*)(*(__int64(__fastcall**)(SimpleContainer*, __int64))(*(uintptr_t*)offhandContainer + 56i64))(
            offhandContainer,
            1i64);
    }

    ItemStack* getArmor(int slot) {
        ActorEquipmentComponent* actorEquipmentComponent = getActorEquipmentComponent();
        if (actorEquipmentComponent == nullptr)
            return nullptr;

        return actorEquipmentComponent->armorContainer->getItem(slot);
    }

    bool hasEffect(MobEffect* effect) {
        using hasEffect_t = bool(__thiscall*)(Actor*, MobEffect*);
        hasEffect_t func = (hasEffect_t)Addresses::Actor_hasEffect;
        if (!effect || !func)
            return false;
        return func(this, effect);
    }

    MobEffectInstance* getEffect(MobEffect* effect) {
        using getEffect_t = MobEffectInstance*(__thiscall*)(Actor*, MobEffect*);
        getEffect_t func = (getEffect_t)Addresses::Actor_getEffect;
        if (!effect || !func)
            return nullptr;
        return func(this, effect);
    }

    void setPos(const Vec3<float>& pos) {
        using func_t = __int64(__thiscall*)(Actor*, const Vec3<float>&);
        func_t Func = (func_t)(Addresses::Actor_setPos);
        if (!Func)
            return;
        Func(this, pos);
    }

    bool hasHorizontalCollision() {
        using func_t = bool(__thiscall*)(__int64, __int64);
        static func_t Func = (func_t)Addresses::ActorCollision_hasHorizontalCollision;
        __int64 a1 = *(__int64*)((__int64)this + 0x10);
        __int64 a2 = (__int64)&(*(__int64*)((__int64)this + 0x18));
        return Func(a1, a2);
    }
    AttributesComponent* getAttributesComponent() {
        return getComponent<AttributesComponent>();
    }

    AttributeInstance* getAttribute(int id) {
        AttributesComponent* ac = getAttributesComponent();
        if (!ac)
            return nullptr;
        auto& map = ac->baseAttributeMap.attributes;
        auto it = map.find(id);
        if (it != map.end()) {
            return &it->second;
        }
        return nullptr;
    }

    int32_t getHurtTime() {
        MobHurtTimeComponent* c = getComponent<MobHurtTimeComponent>();
        return c ? c->hurtTime : 0;
    }

    AttributeInstance* getAttribute(AttributeId id) {
        return getAttribute((int)id);
    }
    float getFallDistance() {
        FallDistanceComponent* c = getComponent<FallDistanceComponent>();
        return c ? c->fallDistance : 0.f;
    }

    void setFallDistance(float distance) {
        FallDistanceComponent* c = getComponent<FallDistanceComponent>();
        if (c)
            c->fallDistance = distance;
    }

    float getAbsorption() {
        AttributeInstance* attr = getAttribute(AttributeId::Absorption);
        return attr ? attr->currentValue : 0.f;
    }

    float getHealth() {
        AttributeInstance* attr = getAttribute(AttributeId::Health);
        return attr ? attr->currentValue : 0.f;
    }

    void lerpMotion(const Vec3<float>& delta) {
        MemoryUtil::CallVFunc<24, void, const Vec3<float>&>(this, delta);
    }

    static bool tryIsAlive(Actor* a) {
        return a != nullptr && reinterpret_cast<uintptr_t>(a) >= 0x10000;
    }

    bool isAlive() {
        return this != nullptr && reinterpret_cast<uintptr_t>(this) >= 0x10000;
    }

    ItemStack* getCarriedItem() {
        return MemoryUtil::CallVFunc<83, ItemStack*>(this);
    }

    void setOffhandSlot(ItemStack* itemStack) {
        MemoryUtil::CallVFunc<84, void, ItemStack*>(this, itemStack);
    }

    AnimationComponent* getAnimationComponent() {
        return MemoryUtil::CallVFunc<115, AnimationComponent*>(this);
    }

    void swing() {
        // 1.26.70.3: Actor::swing vfunc 0x6D (was 0x6E/117)
        MemoryUtil::CallVFunc<0x6D, void>(this);
    }

    int getCommandPermissionLevel() {
        return MemoryUtil::CallVFunc<0x66, int>(this);
    }
    EntityContext* getEntityContext()
    {
        uintptr_t address = reinterpret_cast<uintptr_t>(this);
        return reinterpret_cast<EntityContext*>((uintptr_t)this + 0x8); // 1.21.2
    }
public:
    virtual bool getStatusFlag(ActorFlags flag);
    virtual void setStatusFlag(ActorFlags flag, bool value);
};
