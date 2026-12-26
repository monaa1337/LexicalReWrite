#include "ElytraFly.h"
static float Speedy = 4.0f;
ElytraFly::ElytraFly() : Module("ElytraFly", "Extend reach.", Category::MOVEMENT) {
    registerSetting(new KeybindSetting("Up Key", "Key for up", &upKey, 0));
    registerSetting(new KeybindSetting("Down Key", "Key for down", &downKey, 0));
    registerSetting(new SliderSetting<float>("X-Axis", "NULL", &Speed, 25.f, 0.f, 50.f));
    registerSetting(new SliderSetting<float>("Y-Axis", "NULL", &Speedy, 25.f, 0.f, 50.f));
}
Vec2<float> getKotion(float speed) {
    LocalPlayer* lp = Game::getLocalPlayer();
    ActorRotationComponent* rot = lp ? lp->getActorRotationComponent() : nullptr;
    if (!rot) return Vec2<float>(0.f, 0.f);
    float playerYaw = rot->presentRot.y;
    bool w = Game::isKeyDown('W');
    bool a = Game::isKeyDown('A');
    bool s = Game::isKeyDown('S');
    bool d = Game::isKeyDown('D');
    if (w) {
        if (!a && !d) playerYaw += 90.0f;
        if (a) playerYaw += 45.0f;
        else if (d) playerYaw += 135.0f;
    }
    else if (s) {
        if (!a && !d) playerYaw -= 90.0f;
        if (a) playerYaw -= 45.0f;
        else if (d) playerYaw -= 135.0f;
    }
    else {
        if (!a && d) playerYaw += 180.0f;
    }
    float calcYaw = playerYaw * 0.01745329251f;
    return Vec2<float>(cos(calcYaw) * speed / 10.0f, sin(calcYaw) * speed / 10.0f);
}
bool isZoving(bool jumpCheck) {
    if (!Game::canUseMoveKeys()) return false;
    if (Game::isKeyDown('W') || Game::isKeyDown('A') || Game::isKeyDown('S') || Game::isKeyDown('D')) return true;
    if (jumpCheck && Game::isKeyDown(VK_SPACE)) return true;
    return false;
}

void setpseeed(float speed) {
    LocalPlayer* lp = Game::getLocalPlayer();
    StateVectorComponent* sv = lp ? lp->getStateVectorComponent() : nullptr;
    if (!sv) return;
    Vec2<float> motion = getKotion(speed);
    if (!isZoving(false)) {
        motion.x = 0.f;
        motion.y = 0.f;
    }
    sv->velocity.x = motion.x;
    sv->velocity.z = motion.y;
}

void ElytraFly::onClientTick() {
    LocalPlayer* lp = Game::getLocalPlayer();
    if (!lp) return;
    onNormalTick(lp);
}

void ElytraFly::onNormalTick(LocalPlayer* localPlayer) {
    if (!localPlayer) return;
    StateVectorComponent* sv = localPlayer->getStateVectorComponent();
    AABBShapeComponent* shape = localPlayer->getAABBShapeComponent();
    if (!sv || !shape) return;
    bool isRightSize = shape->height <= 0.65f;
    if (isRightSize) {
        setpseeed(Speed);
        if (Game::isKeyDown(upKey)) sv->velocity.y = Speedy / 10.0f;
        else if (Game::isKeyDown(downKey)) sv->velocity.y = -Speedy / 10.0f;
        else sv->velocity.y = 0.05f;
    }
}