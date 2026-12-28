#pragma once
#include "../FuncHook.h"
#include "../../../../Client.h"
#include "../../../../../SDK/Network/MinecraftPackets.h"
#include "../../../../../SDK/Offsets.hpp"
#include <cstring>

class SendChatMessageHook : public FuncHook {
private:
	using func_t = bool(__fastcall*)(__int64, const std::string&);
	static inline func_t oFunc = nullptr;

	struct alignas(8) McPacketString {
		union {
			char buf[16];
			char* ptr;
		};
		size_t size;
		size_t cap;
	};

	static void initPacketMcString(McPacketString* dst, const char* src, size_t len) {
		std::memset(dst, 0, sizeof(McPacketString));
		dst->size = 0;
		dst->cap = 15;
		if (!src || len == 0)
			return;
		if (len <= 15) {
			std::memcpy(dst->buf, src, len);
			dst->buf[len] = '\0';
			dst->size = len;
			dst->cap = 15;
			return;
		}
		using MallocFn = void* (__cdecl*)(size_t);
		static MallocFn ucrtMalloc = reinterpret_cast<MallocFn>(GetProcAddress(GetModuleHandleA("ucrtbase.dll"), "malloc"));
		if (!ucrtMalloc)
			return;
		size_t allocCap = (len + 16) & ~static_cast<size_t>(15);
		char* mem = reinterpret_cast<char*>(ucrtMalloc(allocCap));
		if (!mem)
			return;
		std::memcpy(mem, src, len);
		mem[len] = '\0';
		dst->ptr = mem;
		dst->size = len;
		dst->cap = allocCap - 1;
	}

	static bool sendPacketRaw(PacketSender* sender, Packet* pkt, unsigned long& outExc, uintptr_t& outAddr) {
		outExc = 0;
		outAddr = 0;
		if (!sender || !pkt)
			return false;
		__try {
			sender->sendToServer(pkt);
			return true;
		}
		__except (outExc = GetExceptionCode(), outAddr = reinterpret_cast<uintptr_t>(GetExceptionInformation()->ExceptionRecord->ExceptionAddress), EXCEPTION_EXECUTE_HANDLER) {
			return false;
		}
	}

	static PacketSender* resolveClientPacketSender(LocalPlayer* lp) {
		if (Game::clientInstance && EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(Game::clientInstance), Offsets::ClientInstance::packetSender + sizeof(uintptr_t))) {
			PacketSender* ciSender = *reinterpret_cast<PacketSender**>(reinterpret_cast<uintptr_t>(Game::clientInstance) + Offsets::ClientInstance::packetSender);
			if (ciSender && EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(ciSender), sizeof(uintptr_t)))
				return ciSender;
		}
		if (lp && lp->level)
			return lp->level->getPacketSender();
		return nullptr;
	}

	static bool sendTextPacketDirect(const char* text, size_t len) {
		if (!text || len == 0 || !Addresses::MinecraftPackets_createPacket) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
			logF("[CHAT] direct skip: createPacket=%p", (void*)Addresses::MinecraftPackets_createPacket);
#endif
			return false;
		}
		LocalPlayer* lp = Game::getLocalPlayer();
		if (!lp || !lp->level) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
			logF("[CHAT] direct skip: lp=%p lvl=%p", (void*)lp, lp ? (void*)lp->level : nullptr);
#endif
			return false;
		}
		PacketSender* sender = resolveClientPacketSender(lp);
		if (!sender) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
			logF("[CHAT] direct skip: sender=null");
#endif
			return false;
		}
		std::shared_ptr<Packet> pkt = MinecraftPackets::createPacket(PacketID::Text);
		if (!pkt) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
			logF("[CHAT] direct skip: pkt=null");
#endif
			return false;
		}
		uintptr_t raw = reinterpret_cast<uintptr_t>(pkt.get());
		*reinterpret_cast<uint8_t*>(raw + Offsets::Packets::TextPacket::type) = static_cast<uint8_t>(TextPacketType::Chat);
		char authorBuf[128]{};
		size_t authorLen = 0;
		bool hasAuthor = tryReadMcString(lp->getNameTag(), authorBuf, sizeof(authorBuf), authorLen) && authorLen > 0;
		if (hasAuthor) {
			initPacketMcString(reinterpret_cast<McPacketString*>(raw + Offsets::Packets::TextPacket::author), authorBuf, authorLen);
		}
		initPacketMcString(reinterpret_cast<McPacketString*>(raw + Offsets::Packets::TextPacket::message), text, len);
		*reinterpret_cast<uint8_t*>(raw + 0x98) = 0;
		*reinterpret_cast<uint8_t*>(raw + 0xA0) = 0;
		if (hasAuthor) {
			initPacketMcString(reinterpret_cast<McPacketString*>(raw + 0xA8), authorBuf, authorLen);
			initPacketMcString(reinterpret_cast<McPacketString*>(raw + 0xC8), text, len);
			*reinterpret_cast<uint8_t*>(raw + 0xE8) = 1;
		}
		else {
			initPacketMcString(reinterpret_cast<McPacketString*>(raw + 0xA8), text, len);
			*reinterpret_cast<uint8_t*>(raw + 0xE8) = 0;
		}
		*reinterpret_cast<int32_t*>(raw + 0xF0) = 5;
		unsigned long excCode = 0;
		uintptr_t excAddr = 0;
		bool sent = sendPacketRaw(sender, pkt.get(), excCode, excAddr);
		if (sent) {
			if (hasAuthor)
				Client::DisplayClientMessage("<%s> %s", authorBuf, text);
			else
				Client::DisplayClientMessage("%s", text);
		}
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		uintptr_t vt = EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(sender), sizeof(uintptr_t)) ? *reinterpret_cast<uintptr_t*>(sender) : 0;
		logF("[CHAT] direct send=%d sender=%p vt=%p exc=0x%lX addr=%p author=%s msg=%s", sent ? 1 : 0, (void*)sender, (void*)vt, excCode, (void*)excAddr, authorBuf, text);
#endif
		return sent;
	}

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

	static bool SendChatMessageCallback(__int64 _this, const std::string& message) {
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
			if (sendTextPacketDirect(buf, len)) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
				logF("[CHAT] sent TextPacket: %s", buf);
#endif
				return true;
			}
			bool res = oFunc ? oFunc(_this, message) : false;
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
			logF("[CHAT] send: %s ret=%d (oFunc=%p)", buf, res ? 1 : 0, (void*)oFunc);
#endif
			return res;
		}
		return oFunc ? oFunc(_this, message) : false;
	}
public:
	SendChatMessageHook() {
		OriginFunc = (void*)&oFunc;
		func = (void*)&SendChatMessageCallback;
	}
};