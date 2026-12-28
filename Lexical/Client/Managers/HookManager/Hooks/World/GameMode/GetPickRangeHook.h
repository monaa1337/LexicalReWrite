#pragma once
#include "../../FuncHook.h"
#include "../../../../ModuleManager/Modules/Category/Combat/Reach.h"

class GetPickRangeHook : public FuncHook {
private:
    using func_t = float(__thiscall*)(GameMode*, InputMode const&, bool);
    static inline func_t oFunc;

    static float GameModeGetPickRangeCallback(GameMode* _this, InputMode const& currentInputMode, bool isVR) {
        if (_this != nullptr && EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(_this), 0x18)) {
            LocalPlayer* lp = Game::getLocalPlayer();
            if (lp != nullptr && _this->player == lp) {
                Game::liveGameMode = _this;
            }
        }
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
