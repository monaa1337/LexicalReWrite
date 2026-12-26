#include "Client.h"

#include "../Utils/FileUtil.h"
#include "../Utils/NetworkUtil.h"
#include "../Utils/Logger.h"
#include "../SDK/Signatures.hpp"
#include <mutex>
#include <queue>

static std::mutex g_chatQueueMutex;
static std::queue<std::string> g_chatQueue;

using GuiDisplayMsgFn = void(__fastcall*)(GuiData*, const std::string&, bool);

static bool callGuiDisplayMsgRaw(GuiDisplayMsgFn fn, GuiData* guiData, const std::string* msg, bool filterProfanity) {
	if (!fn || !guiData || !msg)
		return false;
	__try {
		fn(guiData, *msg, filterProfanity);
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static GuiDisplayMsgFn resolveGuiDisplayMsg() {
	static bool resolved = false;
	static GuiDisplayMsgFn fn = nullptr;
	if (!resolved) {
		resolved = true;
		uintptr_t addr = Signatures::scanPattern(Signatures::Patterns::GuiData_displayClientMessage);
		fn = reinterpret_cast<GuiDisplayMsgFn>(addr);
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		logF("[CHAT] GuiData::displayClientMessage = %p", (void*)fn);
#endif
	}
	return fn;
}

void Client::flushChatQueue() {
	if (!Game::clientInstance)
		return;
	GuiData* gd = Game::clientInstance->getGuiData();
	if (!gd || reinterpret_cast<uintptr_t>(gd) < 0x10000)
		return;

	std::queue<std::string> local;
	{
		std::lock_guard<std::mutex> lock(g_chatQueueMutex);
		if (g_chatQueue.empty())
			return;
		std::swap(local, g_chatQueue);
	}

	GuiDisplayMsgFn fn = resolveGuiDisplayMsg();
	while (!local.empty()) {
		std::string msg = std::move(local.front());
		local.pop();
		bool shown = false;
		if (fn != nullptr) {
			shown = callGuiDisplayMsgRaw(fn, gd, &msg, false);
		}
		if (!shown) {
			NotificationManager::addNotification(msg, 5.f);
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

	{
		std::lock_guard<std::mutex> lock(g_chatQueueMutex);
		g_chatQueue.emplace(message);
	}
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
	logF("[CHAT] %s", message);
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