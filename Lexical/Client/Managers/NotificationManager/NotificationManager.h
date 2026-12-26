#pragma once
#include <mutex>
#include <string>
#include <vector>
#include "../../Utils/Maths.h"

struct NotificationBase {
	std::string message;
	float duration;
	float maxDuration;

	Vec2<float> pos;
	Vec2<float> vel;
	bool initialized = false;

	NotificationBase(std::string Message, float Duration = 3.f) {
		this->message = Message;
		this->duration = Duration;
		this->maxDuration = Duration;
		this->pos = Vec2<float>(0.f, 0.f);
		this->vel = Vec2<float>(0.f, 0.f);
	}
};

class NotificationManager {
private:
	static inline std::vector<NotificationBase*> notifList;
	static inline std::mutex notifMutex;
public:
	static inline void addNotification(std::string message, float duration) {
		std::lock_guard<std::mutex> lock(notifMutex);
		notifList.push_back(new NotificationBase(message, duration));
	}
	static void Render();
};