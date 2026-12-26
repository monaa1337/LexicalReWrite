#include "FileUtil.h"

std::string FileUtil::getRoamingStatePath() {
	static std::string RoamingStatePath = (std::string(getenv("AppData")) + "\\Minecraft Bedrock\\");
	return RoamingStatePath;
}

std::string FileUtil::getClientPath() {
	static std::string ClientPath = getRoamingStatePath() + "Lexical\\";
	return ClientPath;
}

#include <windows.h>
#include <mmsystem.h>
#include <thread>
#include <mutex>
#include <vector>
#include <atomic>
#include <iostream>
#include <functional>
#include <algorithm>
#include <cctype>
#pragma comment(lib, "winmm.lib")   
#pragma comment(lib, "urlmon.lib")  

static std::vector<std::thread> soundThreads;
static std::mutex soundMutex;
static std::atomic<bool> soundClosed{ false };
static std::atomic<uint64_t> soundAliasCounter{ 0 };

static std::string toLowerCopy(std::string value) {
	std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) {
		return static_cast<char>(std::tolower(c));
	});
	return value;
}

static std::string extractExtension(const std::string& url) {
	std::string clean = url;
	size_t cutPos = clean.find_first_of("?#");
	if (cutPos != std::string::npos) {
		clean = clean.substr(0, cutPos);
	}
	size_t slashPos = clean.find_last_of("/\\");
	size_t dotPos = clean.find_last_of('.');
	if (dotPos == std::string::npos || (slashPos != std::string::npos && dotPos < slashPos)) {
		return ".wav";
	}
	std::string ext = toLowerCopy(clean.substr(dotPos));
	if (ext == ".mp3" || ext == ".wav") {
		return ext;
	}
	return ".wav";
}

void FileUtil::closeSound() {
	soundClosed = true;
	std::lock_guard<std::mutex> lock(soundMutex);
	mciSendStringA("close all", NULL, 0, NULL);
}

void FileUtil::joinSoundThreads() {
	soundClosed = true;
	std::vector<std::thread> threads;
	{
		std::lock_guard<std::mutex> lock(soundMutex);
		threads.swap(soundThreads);
	}
	for (auto& thread : threads) {
		if (thread.joinable())
			thread.join();
	}
}

void PlayWithMCI(const std::string& filePath, bool loop) {
	std::lock_guard<std::mutex> lock(soundMutex);
	if (soundClosed) {
		return;
	}
	std::string lowerPath = toLowerCopy(filePath);
	std::string alias = "lexical_snd_" + std::to_string(++soundAliasCounter);
	std::string openCommand = "open \"" + filePath + "\"";
	if (lowerPath.size() >= 4 && lowerPath.compare(lowerPath.size() - 4, 4, ".mp3") == 0) {
		openCommand += " type mpegvideo";
	}
	else if (lowerPath.size() >= 4 && lowerPath.compare(lowerPath.size() - 4, 4, ".wav") == 0) {
		openCommand += " type waveaudio";
	}
	openCommand += " alias " + alias;
	if (mciSendStringA(openCommand.c_str(), NULL, 0, NULL) != 0) {
		return;
	}
	std::string playCommand = "play " + alias;
	if (loop) {
		playCommand += " repeat";
	}
	mciSendStringA(playCommand.c_str(), NULL, 0, NULL);
}

void FileUtil::PlaySoundFromUrl(const std::string& url, float volume, bool loop) {
	if (soundClosed)
		return;
	std::thread soundThread([url, volume, loop]() {
		(void)volume;
		const char* tempEnv = std::getenv("TEMP");
		if (tempEnv == nullptr) {
			return;
		}
		size_t urlHash = std::hash<std::string>{}(url);
		std::string ext = extractExtension(url);
		std::string fileName = "sound_" + std::to_string(urlHash) + ext;
		std::string filePath = std::string(tempEnv) + "\\" + fileName;

		if (GetFileAttributesA(filePath.c_str()) == INVALID_FILE_ATTRIBUTES) {
			std::cout << "Downloading file from: " << url << std::endl;
			HRESULT hr = URLDownloadToFileA(NULL, url.c_str(), filePath.c_str(), 0, NULL);
			if (FAILED(hr)) {
				std::cerr << "Failed to download file: " << url << std::endl;
				return;
			}
		}

		if (!soundClosed) {
			PlayWithMCI(filePath, loop);
		}
		});
	std::lock_guard<std::mutex> lock(soundMutex);
	soundThreads.push_back(std::move(soundThread));
}
