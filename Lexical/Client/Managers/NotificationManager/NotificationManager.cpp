#include "NotificationManager.h"
#include "../../SDK/Game.h"
#include "../../Renderer/D2D.h"
#include "../../Utils/TimerUtil.h"

void NotificationManager::Render() {
	Vec2<float> windowSize = D2D::getWindowSize();
	if (windowSize.x <= 0.f || windowSize.y <= 0.f)
		return;

	float dt = (D2D::deltaTime > 0.f && D2D::deltaTime < 0.25f) ? D2D::deltaTime : 0.016f;
	float lerpFactor = dt * 8.f;
	if (lerpFactor > 1.f)
		lerpFactor = 1.f;

	float textSize = 1.f;
	float textPaddingX = 3.f;
	float textPaddingY = -1.f;
	float textHeight = D2D::getTextHeight("", textSize);

	float offsetX = 12.f;
	float offsetY = 35.f;

	float posY = windowSize.y - (textHeight + textPaddingY * 2.f) - offsetY;

	std::lock_guard<std::mutex> lock(notifMutex);
	for (int i = 0; i < (int)notifList.size(); i++) {
		auto& notif = notifList[i];
		if (!notif) {
			notifList.erase(notifList.begin() + i);
			i--;
			continue;
		}
		std::string message = notif->message;
		float textWidth = D2D::getTextWidth(message, textSize);

		if (!notif->initialized) {
			notif->pos = Vec2<float>(windowSize.x, posY);
			notif->initialized = true;
		}

		if (notif->duration > 0.f) {
			Vec2<float> posTo = Vec2<float>(windowSize.x - offsetX - textWidth - (textPaddingX * 2.f), posY);
			notif->pos.x = Math::lerp(notif->pos.x, posTo.x, lerpFactor);
			notif->pos.y = Math::lerp(notif->pos.y, posTo.y, lerpFactor);
			notif->duration -= dt;
		}
		else {
			if (notif->pos.x < windowSize.x) {
				notif->pos.x += notif->vel.x;
				notif->pos.y = Math::lerp(notif->pos.y, posY, lerpFactor);
				notif->vel.x += dt * 30.f;
			}
			else {
				delete notif;
				notifList.erase(notifList.begin() + i);
				i--;
				continue;
			}
		}

		float denom = offsetX + textWidth + (textPaddingX * 2.f);
		float anim = (denom > 0.001f) ? (windowSize.x - notif->pos.x) / denom : 0.f;
		if (anim < 0.f)
			anim = 0.f;
		if (anim > 1.f)
			anim = 1.f;

		Vec4<float> rectPos = Vec4<float>(notif->pos.x,
										  notif->pos.y,
										  notif->pos.x + textWidth + (textPaddingX * 2.f),
										  notif->pos.y + textHeight + (textPaddingY * 2.f));

		Vec2<float> textPos = Vec2<float>(rectPos.x + textPaddingX, rectPos.y + textPaddingY);

		D2D::fillRectangle(rectPos, UIColor(0, 0, 0, (int)(135 * anim)));
		D2D::drawText(textPos, message, UIColor(255, 255, 255, (int)(255 * anim)), textSize);

		posY -= ((textHeight + (textPaddingY * 2.f)) + (12.f * textSize)) * anim;
	}
}