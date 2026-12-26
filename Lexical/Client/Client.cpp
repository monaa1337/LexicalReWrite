#include "Client.h"

#include "../Utils/FileUtil.h"
#include "../Utils/NetworkUtil.h"
#include "../Utils/Logger.h"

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

	NotificationManager::addNotification(std::string(message), 5.f); // safe output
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