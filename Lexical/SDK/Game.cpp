#include "Game.h"
#include "../Client/Client.h"

ClientInstance* Game::clientInstance = nullptr;
GameMode* Game::liveGameMode = nullptr;
void* Game::keyMapPtr = nullptr;
void* Game::keyMousePtr = nullptr;
bool Game::keys[256] = {};
bool Game::mouseDown[8] = {};
int Game::viewPerspectiveMode = 0;

void Game::setKeyState(uint32_t key, bool isDown) {
	if (key < 256) {
		keys[key] = isDown;
	}
}

void Game::setMouseState(uint32_t button, bool isDown) {
	if (button < 8) {
		mouseDown[button] = isDown;
	}
}

bool Game::isKeyDown(uint32_t key) {
	if (key >= 256) {
		return false;
	}
	if (keyMapPtr != nullptr) {
		return *reinterpret_cast<bool*>((uintptr_t)keyMapPtr + ((uintptr_t)key * 0x4));
	}
	if (keys[key]) {
		return true;
	}
	return (GetAsyncKeyState(static_cast<int>(key)) & 0x8000) != 0;
}

bool Game::isLeftClickDown() {
	if (mouseDown[1]) {
		return true;
	}
	return (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
}

bool Game::isRightClickDown() {
	if (mouseDown[2]) {
		return true;
	}
	return (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
}

void Game::DisplayClientMessage(const char* fmt, ...) {
	if (clientInstance == nullptr)
		return;
	LocalPlayer* localPlayer = Game::getLocalPlayer();
	if (localPlayer == nullptr)
		return;

	va_list arg;
	va_start(arg, fmt);
	char message[300];
	vsprintf_s(message, 300, fmt, arg);
	va_end(arg);

	Client::DisplayClientMessage("%s", message);
}