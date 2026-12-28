#include "Client.h"

#include "../Utils/FileUtil.h"
#include "../Utils/NetworkUtil.h"
#include "../Utils/Logger.h"
#include "../SDK/Signatures.hpp"
#include "../SDK/World/EnttLookup.h"
#include <cstring>
#include <mutex>
#include <queue>
#include <string>

static std::mutex g_chatQueueMutex;
static std::queue<std::string> g_chatQueue;

struct alignas(8) McString {
	union {
		char buf[16];
		char* ptr;
	};
	size_t size;
	size_t cap;
};

static_assert(sizeof(McString) == 32, "McString must match MSVC Release std::string ABI");

using UcrtMallocFn = void* (__cdecl*)(size_t);
using UcrtFreeFn = void(__cdecl*)(void*);
using GuiDataDisplayChatFn = __int64(__fastcall*)(GuiData*, const McString*, const McString*, short, char);

static void initEmptyMcString(McString* dst) {
	std::memset(dst, 0, sizeof(McString));
	dst->size = 0;
	dst->cap = 15;
}

static bool initMcString(McString* dst, const char* src, size_t len) {
	initEmptyMcString(dst);
	if (!src || len == 0)
		return true;
	if (len <= 15) {
		std::memcpy(dst->buf, src, len);
		dst->buf[len] = '\0';
		dst->size = len;
		dst->cap = 15;
		return true;
	}
	static UcrtMallocFn ucrtMalloc = reinterpret_cast<UcrtMallocFn>(GetProcAddress(GetModuleHandleA("ucrtbase.dll"), "malloc"));
	if (!ucrtMalloc)
		return false;
	size_t allocCap = (len + 16) & ~static_cast<size_t>(15);
	char* mem = reinterpret_cast<char*>(ucrtMalloc(allocCap));
	if (!mem)
		return false;
	std::memcpy(mem, src, len);
	mem[len] = '\0';
	dst->ptr = mem;
	dst->size = len;
	dst->cap = allocCap - 1;
	return true;
}

static std::string sanitizeUtf8Message(const std::string& input) {
	std::string out;
	out.reserve(input.size());
	for (size_t i = 0; i < input.size(); ++i) {
		unsigned char c0 = static_cast<unsigned char>(input[i]);
		if (c0 == 0xC3 && (i + 3) < input.size()) {
			unsigned char c1 = static_cast<unsigned char>(input[i + 1]);
			unsigned char c2 = static_cast<unsigned char>(input[i + 2]);
			unsigned char c3 = static_cast<unsigned char>(input[i + 3]);
			if (c1 == 0x82 && c2 == 0xC2 && c3 == 0xA7) {
				out.push_back(static_cast<char>(0xC2));
				out.push_back(static_cast<char>(0xA7));
				i += 3;
				continue;
			}
		}
		out.push_back(static_cast<char>(c0));
	}
	return out;
}

static bool isValidGuiDataPtr(GuiData* gd) {
	if (!EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(gd), 0x190))
		return false;
	__try {
		uintptr_t base = reinterpret_cast<uintptr_t>(gd);
		uintptr_t ciPtr = *reinterpret_cast<uintptr_t*>(base + 0x98);
		if (!EnttLookup::isValidPtr(ciPtr))
			return false;
		uintptr_t vecBegin = *reinterpret_cast<uintptr_t*>(base + 0x178);
		uintptr_t vecEnd = *reinterpret_cast<uintptr_t*>(base + 0x180);
		uintptr_t vecCap = *reinterpret_cast<uintptr_t*>(base + 0x188);
		if (vecBegin == 0 && vecEnd == 0 && vecCap == 0)
			return true;
		if (!EnttLookup::isValidPtr(vecBegin) || !EnttLookup::isValidPtr(vecEnd) || !EnttLookup::isValidPtr(vecCap))
			return false;
		if (vecEnd < vecBegin || vecCap < vecEnd)
			return false;
		if (((vecEnd - vecBegin) % 0x118) != 0 || ((vecCap - vecBegin) % 0x118) != 0)
			return false;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static GuiDataDisplayChatFn resolveGuiDataDisplayChat() {
	static bool resolved = false;
	static GuiDataDisplayChatFn fn = nullptr;
	if (!resolved) {
		resolved = true;
		uintptr_t addr = Signatures::scanPattern(Signatures::Patterns::GuiData_displayChatMessage);
		fn = reinterpret_cast<GuiDataDisplayChatFn>(addr);
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		logF("[CHAT] GuiData::displayChatMessage = %p", (void*)fn);
#endif
	}
	return fn;
}

struct alignas(8) OptMcString {
	McString str;
	uint8_t hasValue;
	uint8_t pad[7];
};

static bool callGuiDataDisplayChatRaw(GuiDataDisplayChatFn fn, GuiData* gd, const char* text, size_t len) {
	if (!fn || !isValidGuiDataPtr(gd) || !text || len == 0)
		return false;
	McString msg{};
	OptMcString empty{};
	if (!initMcString(&msg, text, len))
		return false;
	initEmptyMcString(&empty.str);
	empty.hasValue = 0;
	bool ok = false;
	__try {
		fn(gd, &msg, reinterpret_cast<const McString*>(&empty), 0, 0);
		ok = true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		ok = false;
	}
	if (msg.cap >= 16 && msg.ptr) {
		static UcrtFreeFn ucrtFree = reinterpret_cast<UcrtFreeFn>(GetProcAddress(GetModuleHandleA("ucrtbase.dll"), "free"));
		if (ucrtFree)
			ucrtFree(msg.ptr);
	}
	return ok;
}

struct GuiDataRef {
	uint8_t* flagPtr;
	volatile long* refBlock;
	GuiData* ptr;
};

static bool tryAcquireRealGuiData(LocalPlayer* lp, GuiDataRef& outRef) {
	outRef = {};
	if (!lp || !EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(lp), 0xDB8))
		return false;
	__try {
		uintptr_t iface = *reinterpret_cast<uintptr_t*>(reinterpret_cast<uintptr_t>(lp) + 0xDB0);
		if (!EnttLookup::isReadableRange(iface, 0x10))
			return false;
		void** vt = *reinterpret_cast<void***>(iface);
		if (!EnttLookup::isReadableRange(reinterpret_cast<uintptr_t>(vt), 0x5F8))
			return false;
		using get_gui_t = void(__fastcall*)(uintptr_t, GuiDataRef*);
		get_gui_t fn = reinterpret_cast<get_gui_t>(vt[0x5F0 / 8]);
		if (!fn)
			return false;
		fn(iface, &outRef);
		if (!outRef.flagPtr || *outRef.flagPtr == 0 || !outRef.ptr)
			return false;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		outRef = {};
		return false;
	}
}

static void releaseRealGuiData(GuiDataRef& ref) {
	if (!ref.refBlock)
		return;
	__try {
		if (InterlockedDecrement(ref.refBlock + 2) == 0) {
			void** vt = *reinterpret_cast<void***>(const_cast<long*>(ref.refBlock));
			if (vt && vt[0]) {
				using destroy_t = void(__fastcall*)(volatile long*);
				reinterpret_cast<destroy_t>(vt[0])(ref.refBlock);
			}
			if (InterlockedDecrement(ref.refBlock + 3) == 0) {
				if (vt && vt[1]) {
					using del_t = void(__fastcall*)(volatile long*);
					reinterpret_cast<del_t>(vt[1])(ref.refBlock);
				}
			}
		}
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
	}
	ref = {};
}

void Client::flushChatQueue() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (!lp)
		return;
	{
		std::lock_guard<std::mutex> lock(g_chatQueueMutex);
		if (g_chatQueue.empty())
			return;
	}
	GuiDataDisplayChatFn fn = resolveGuiDataDisplayChat();
	if (!fn)
		return;
	GuiDataRef gdRef{};
	if (!tryAcquireRealGuiData(lp, gdRef)) {
		releaseRealGuiData(gdRef);
		return;
	}
	if (!isValidGuiDataPtr(gdRef.ptr)) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		static bool loggedInvalid = false;
		if (!loggedInvalid && gdRef.ptr != nullptr) {
			loggedInvalid = true;
			uintptr_t base = reinterpret_cast<uintptr_t>(gdRef.ptr);
			if (EnttLookup::isReadableRange(base, 0x190)) {
				logF("[CHAT] realGuiData invalid: gd=%p ciField=%p vec=(%p,%p,%p)",
					(void*)gdRef.ptr,
					(void*)*reinterpret_cast<uintptr_t*>(base + 0x98),
					(void*)*reinterpret_cast<uintptr_t*>(base + 0x178),
					(void*)*reinterpret_cast<uintptr_t*>(base + 0x180),
					(void*)*reinterpret_cast<uintptr_t*>(base + 0x188));
			}
		}
#endif
		releaseRealGuiData(gdRef);
		return;
	}
	std::queue<std::string> local;
	{
		std::lock_guard<std::mutex> lock(g_chatQueueMutex);
		std::swap(local, g_chatQueue);
	}
	while (!local.empty()) {
		std::string msg = std::move(local.front());
		local.pop();
		bool ok = callGuiDataDisplayChatRaw(fn, gdRef.ptr, msg.c_str(), msg.size());
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		logF("[CHAT] displayChat ok=%d gd=%p text=%s", ok ? 1 : 0, (void*)gdRef.ptr, msg.c_str());
#endif
	}
	releaseRealGuiData(gdRef);
}

void AddFont(const std::string& fontPath) {
	std::wstring temp = std::wstring(fontPath.begin(), fontPath.end());
	AddFontResource(temp.c_str());
}

void Client::DisplayClientMessage(const char* fmt, ...) {
	va_list arg;
	va_start(arg, fmt);
	char message[300];
	vsprintf_s(message, 300, fmt, arg);
	va_end(arg);

	std::string sanitized = sanitizeUtf8Message(message);
	{
		std::lock_guard<std::mutex> lock(g_chatQueueMutex);
		g_chatQueue.emplace(sanitized);
	}
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
	logF("[CHAT] %s", sanitized.c_str());
#endif
}

void Client::init() {
	std::string ClientPath = FileUtil::getClientPath();
	if (!FileUtil::doesFilePathExist(ClientPath)) {
		FileUtil::createPath(ClientPath);
	}

	Logger::init();
	ConfigManager::init();

	Addresses::init();
	MCTF::initMCTF();

	ModuleManager::init();
	CommandManager::init();
	HookManager::init();

	initialized = true;

	Beep(50, 255);
	NotificationManager::addNotification("Successfully injected Lexical", 5.f);

	if (!ConfigManager::doesConfigExist("default"))
		ConfigManager::createNewConfig("default");

	ConfigManager::loadConfig("default");
}

void Client::shutdown() {
	ConfigManager::saveConfig();
	initialized = false;
}
