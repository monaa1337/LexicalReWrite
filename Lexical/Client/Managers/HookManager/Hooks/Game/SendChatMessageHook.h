#pragma once
#include "../FuncHook.h"
#include "../../../../Client.h"

class SendChatMessageHook : public FuncHook {
private:
	using func_t = bool(__thiscall*)(__int64, const std::string&);
	static inline func_t oFunc = nullptr;

	static bool SendChatMessageCallback(__int64 _this, const std::string& message) {
		if (!message.empty()) {
			char firstChar = message[0];
			if (firstChar == CommandManager::prefix) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
				logF("[CHAT] intercept cmd: %s", message.c_str());
#endif
				CommandManager::execute(message);
				return false;
			}
		}
		if (oFunc != nullptr) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
			logF("[CHAT] send: %s (oFunc=%p)", message.c_str(), (void*)oFunc);
#endif
			return oFunc(_this, message);
		}
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		logF("[CHAT] send: %s (oFunc=%p)", message.c_str(), (void*)oFunc);
#endif
		return false;
	}
public:
	SendChatMessageHook() {
		OriginFunc = (void*)&oFunc;
		func = (void*)&SendChatMessageCallback;
	}
};