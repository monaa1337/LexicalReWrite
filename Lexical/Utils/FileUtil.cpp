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
#pragma comment(lib, "winmm.lib")   
#pragma comment(lib, "urlmon.lib")  

static std::vector<std::thread> soundThreads;
static std::mutex soundMutex;
static std::atomic<bool> soundClosed{ false };

void FileUtil::closeSound() {
    soundClosed = true;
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
    mciSendStringA("close sound", NULL, 0, NULL);
    std::string openCommand = "open \"" + filePath + "\" type waveaudio alias sound";
    mciSendStringA(openCommand.c_str(), NULL, 0, NULL);
    std::string playCommand = "play sound";
    if (loop) {
        playCommand += " repeat";
    }
    mciSendStringA(playCommand.c_str(), NULL, 0, NULL);
}

void FileUtil::PlaySoundFromUrl(const std::string& url, float volume, bool loop) {
    if (soundClosed)
        return;
    std::thread soundThread([url, volume, loop]() {
        std::string fileName = "sound_" + std::to_string(time(0)) + ".wav";
        std::string tempPath = std::getenv("TEMP");
        std::string filePath = tempPath + "\\" + fileName;

        if (GetFileAttributesA(filePath.c_str()) == INVALID_FILE_ATTRIBUTES) {
            std::cout << "Downloading file from: " << url << std::endl;
            HRESULT hr = URLDownloadToFileA(NULL, url.c_str(), filePath.c_str(), 0, NULL);
            if (FAILED(hr)) {
                std::cerr << "Failed to download file: " << url << std::endl;
                return;
            }
        }

        PlayWithMCI(filePath, loop);
        });
    std::lock_guard<std::mutex> lock(soundMutex);
    soundThreads.push_back(std::move(soundThread));
}
