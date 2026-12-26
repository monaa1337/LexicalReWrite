#pragma once
#include "Player.h"

class LocalPlayer : public Player {
public:
	void displayClientMessage(const std::string& message) {
		MemoryUtil::CallVFunc<0xC6, void, const std::string&>(this, message); // 1.26.70.3: 0xC6
	}
};
