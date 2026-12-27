#include "Client.h"

#include "../Utils/FileUtil.h"
#include "../Utils/NetworkUtil.h"
#include "../Utils/Logger.h"
#include "../SDK/Signatures.hpp"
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
using GuiDataAddMsgFn = void(__fastcall*)(GuiData*, void*, int);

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
	uintptr_t p = reinterpret_cast<uintptr_t>(gd);
	return p >= 0x100000000ULL && p < 0x00007FFFFFFFFFFFULL && (p & 0x7) == 0;
}

static GuiDataAddMsgFn resolveGuiDataAddMsg() {
	static bool resolved = false;
	static GuiDataAddMsgFn fn = nullptr;
	if (!resolved) {
		resolved = true;
		uintptr_t addr = Signatures::scanPattern(Signatures::Patterns::GuiData_addMessage);
		fn = reinterpret_cast<GuiDataAddMsgFn>(addr);
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		logF("[CHAT] GuiData::addMessage = %p", (void*)fn);
#endif
	}
	return fn;
}

static bool callGuiDataAddMessageRaw(GuiDataAddMsgFn fn, GuiData* gd, const char* text, size_t len) {
	if (!fn || !gd || !text || len == 0)
		return false;
	alignas(16) uint8_t guiMsg[0x118]{};
	*reinterpret_cast<int32_t*>(guiMsg + 0x00) = 0;
	if (!initMcString(reinterpret_cast<McString*>(guiMsg + 0x08), text, len))
		return false;
	initEmptyMcString(reinterpret_cast<McString*>(guiMsg + 0x28));
	initEmptyMcString(reinterpret_cast<McString*>(guiMsg + 0x50));
	initEmptyMcString(reinterpret_cast<McString*>(guiMsg + 0x70));
	initEmptyMcString(reinterpret_cast<McString*>(guiMsg + 0x90));
	initEmptyMcString(reinterpret_cast<McString*>(guiMsg + 0xB0));
	guiMsg[0xD0] = 0;
	initEmptyMcString(reinterpret_cast<McString*>(guiMsg + 0xD8));
	__try {
		fn(gd, guiMsg, 1);
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

void Client::flushChatQueue() {
	if (!Game::clientInstance)
		return;
	GuiData* gd = Game::clientInstance->getGuiData();
	if (!isValidGuiDataPtr(gd))
		return;

	std::queue<std::string> local;
	{
		std::lock_guard<std::mutex> lock(g_chatQueueMutex);
		if (g_chatQueue.empty())
			return;
		std::swap(local, g_chatQueue);
	}

	GuiDataAddMsgFn fn = resolveGuiDataAddMsg();
	while (!local.empty()) {
		std::string msg = sanitizeUtf8Message(local.front());
		local.pop();
		if (msg.empty())
			continue;
		if (fn != nullptr) {
			callGuiDataAddMessageRaw(fn, gd, msg.c_str(), msg.size());
		}
	}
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
