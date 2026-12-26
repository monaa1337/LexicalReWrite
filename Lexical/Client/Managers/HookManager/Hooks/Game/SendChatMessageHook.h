#pragma once
#include "../FuncHook.h"
#include "../../../../Client.h"

class SendChatMessageHook : public FuncHook {
private:
	using func_t = bool(__fastcall*)(__int64, const std::string&, __int64, __int64);
	static inline func_t oFunc = nullptr;

	static bool tryReadMcString(const void* strObj, char* outBuf, size_t maxLen, size_t& outLen) {
		outLen = 0;
		if (!strObj || !outBuf || maxLen == 0)
			return false;
		__try {
			const uint8_t* raw = reinterpret_cast<const uint8_t*>(strObj);
			size_t len = *reinterpret_cast<const size_t*>(raw + 16);
			size_t cap = *reinterpret_cast<const size_t*>(raw + 24);
			if (len == 0 || len >= maxLen || cap < len || cap > 4096)
				return false;
			const char* ptr = (cap >= 16) ? *reinterpret_cast<const char* const*>(raw) : reinterpret_cast<const char*>(raw);
			if (!ptr || reinterpret_cast<uintptr_t>(ptr) < 0x10000)
				return false;
			memcpy(outBuf, ptr, len);
			outBuf[len] = '\0';
			outLen = len;
			return true;
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			outLen = 0;
			return false;
		}
	}

	static bool SendChatMessageCallback(__int64 _this, const std::string& message, __int64 a3, __int64 a4) {
		char buf[512]{};
		size_t len = 0;
		if (tryReadMcString(&message, buf, sizeof(buf), len) && len > 0) {
			if (buf[0] == CommandManager::prefix) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
				logF("[CHAT] intercept cmd: %s", buf);
#endif
				CommandManager::execute(std::string(buf, len));
				return true;
			}
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
			logF("[CHAT] send: %s (oFunc=%p)", buf, (void*)oFunc);
#endif
		}
		if (oFunc != nullptr) {
			return oFunc(_this, message, a3, a4);
		}
		return false;
	}
public:
	SendChatMessageHook() {
		OriginFunc = (void*)&oFunc;
		func = (void*)&SendChatMessageCallback;
	}
};