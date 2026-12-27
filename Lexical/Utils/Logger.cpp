#include "Logger.h"
#include "FileUtil.h"
#include <Windows.h>
#include <iostream>
#include <fstream>

void Logger::init() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	logPath = FileUtil::getClientPath() + "Logs.txt";

	if (FileUtil::doesFilePathExist(logPath))
		FileUtil::deletePath(logPath);
}

void Logger::debugOutput(const char* output, ...) {

	CloseHandle(CreateFileA(logPath.c_str(), GENERIC_WRITE | GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL));

	std::ofstream fStream;
	fStream.open(logPath.c_str(), std::ios::app);

	if (fStream.is_open()) {
		va_list arg;
		va_start(arg, output);
		char message[512];
		vsprintf_s(message, 512, output, arg);
		va_end(arg);

		fStream << message << std::endl;
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		printf("%s\n", message);
		fflush(stdout);
#endif
	}

	fStream.close();
}