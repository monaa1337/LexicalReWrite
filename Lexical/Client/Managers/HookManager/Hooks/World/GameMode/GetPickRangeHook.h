#pragma once
#include "../../FuncHook.h"
#include "../../../../ModuleManager/Modules/Category/Combat/Reach.h"

class GetPickRangeHook : public FuncHook {
private:
    using func_t = float(__thiscall*)(GameMode*, InputMode const&, bool);
    static inline func_t oFunc;

    static float GameModeGetPickRangeCallback(GameMode* _this, InputMode const& currentInputMode, bool isVR) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
        static unsigned long long callCount = 0;
        if ((++callCount % 120) == 1) {
            logF("[GetPickRangeHook] calls=%llu", callCount);
        }
#endif
        static BlockReach* blockReachMod = ModuleManager::getModule<BlockReach>();
        if (blockReachMod && blockReachMod->isEnabled())
            return blockReachMod->blockReach;
        static Reach* reachMod = ModuleManager::getModule<Reach>();
        if (reachMod && reachMod->isEnabled())
            return reachMod->reachValue;
        return oFunc ? oFunc(_this, currentInputMode, isVR) : 0.f;
    }

public:
    GetPickRangeHook() {
        OriginFunc = (void*)&oFunc;
        func = (void*)&GameModeGetPickRangeCallback;
    }
};
