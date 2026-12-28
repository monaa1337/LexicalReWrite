#pragma once
#include "../../Utils/MemoryUtil.h"
#include "../../Utils/Maths.h"
#include "../Offsets.hpp"
#include <functional>

class Actor;
class Player;
class InputMode;
class ItemStack;
class Block;

class GameMode {
public:
	CLASS_MEMBER(Player*, player, Offsets::GameMode::player);
	CLASS_MEMBER(BlockPos, lastBreakPos, Offsets::GameMode::lastBreakPos);
	CLASS_MEMBER(int32_t, lastBreakFace, Offsets::GameMode::lastBreakFace);
	CLASS_MEMBER(float, lastDestroyProgress, Offsets::GameMode::lastDestroyProgress);
	CLASS_MEMBER(float, destroyProgress, Offsets::GameMode::destroyProgress);
private:
    virtual void Destructor(); // 0 // GameMode Destructor
public:
    virtual __int64 startDestroyBlock(Vec3<int> const& pos, unsigned char blockSide, bool& isDestroyedOut); // 1
    virtual __int64 destroyBlock(const Vec3<int>&, unsigned char blockSide); // 2
    virtual __int64 continueDestroyBlock(Vec3<int> const& a1, unsigned char a2, Vec3<float> const& a3, bool& a4); // 3
    virtual __int64 stopDestroyBlock(Vec3<int> const&); // 4
    virtual __int64 startBuildBlock(Vec3<int> const& a1, unsigned char a2, bool auth); // 5
    virtual __int64 buildBlock(Vec3<int> const& a1, unsigned char a2, bool auth); // 6
    virtual __int64 continueBuildBlock(Vec3<int> const& a1, unsigned char a2); // 7
    virtual __int64 stopBuildBlock(); // 8
    virtual __int64 tick(); // 9
    virtual __int64 getPickRange(InputMode const& a1, bool a2); // 10
    virtual __int64 useItem(class ItemStack& a1); // 11
    virtual __int64 useItemOn(ItemStack& a1, Vec3<int> const& a2, unsigned char a3, Vec3<float> const& a4, class Block const* a5); // 12
    virtual __int64 _vt13(); // 13
    virtual __int64 interact(Actor* a1, Vec3<float> const& a2); // 14
    virtual __int64 attack(Actor*); // 15
    virtual __int64 releaseUsingItem(); // 16
    virtual void setTrialMode(bool a1); // 17
    virtual void isInTrialMode(); // 18
    virtual __int64 registerUpsellScreenCallback(std::function<void> a3); // 19
public:
	bool attackAt(Actor* target, const Vec3<float>& hitPos) {
		if (!target)
			return false;
		using attack_t = bool(__fastcall*)(GameMode*, Actor*, const Vec3<float>*);
		void** vt = *reinterpret_cast<void***>(this);
		if (!vt)
			return false;
		attack_t fn = reinterpret_cast<attack_t>(vt[Offsets::GameMode::vtAttack]);
		if (!fn)
			return false;
		return fn(this, target, &hitPos);
	}
	bool baseUseItem(ItemStack* item) {
		if (!item)
			return false;
		using func_t = bool(__thiscall*)(GameMode*, ItemStack*);
		func_t Func = reinterpret_cast<func_t>(Addresses::GameMode_baseUseItem);
		if (Func)
			return Func(this, item);
		return useItem(*item) != 0;
	}

	float getDestroyRate(Block* block) {
		if (!block)
			return 0.f;
		using func_t = float(__thiscall*)(GameMode*, Block*);
		func_t Func = reinterpret_cast<func_t>(Addresses::GameMode_getDestroyRate);
		if (!Func)
			return 1.f;
		return Func(this, block);
	}
};
