#include "NameTags.h"
#include "../../../../../../Utils/Logger.h"

float tagSize = 0.70f;
UIColor friendColor = UIColor(0, 255, 255, 255);
NameTags::NameTags() : Module("NameTags", "Better nametags.", Category::RENDER) {
	registerSetting(new SliderSetting<float>("Size", "NULL", &tagSize, 0.5f, 0.f, 1.f));
	registerSetting(new SliderSetting<float>("Opacity", "NULL", &opacity, 1.f, 0.f, 1.f));
	registerSetting(new BoolSetting("Self", "Render urself", &showSelf, true));
	registerSetting(new BoolSetting("Underline", "Show a line under", &underline, false));
	registerSetting(new BoolSetting("Dynamic Size", "NULL", &dynamicSize, true));
}

static bool envaledchar(char c) {
	return !(c >= 0 && *reinterpret_cast<unsigned char*>(&c) < 128);
}

std::string sanitizex(const std::string& text) {
	std::string out;
	bool wasValid = true;
	for (char c : text) {
		bool isValid = !envaledchar(c);
		if (wasValid) {
			if (!isValid) {
				wasValid = false;
			}
			else {
				out += c;
			}
		}
		else {
			wasValid = isValid;
		}
	}
	return out;
}

static bool safeReadActorData(Actor* actor, Vec3<float>& outEyePos, Vec3<float>& outPos, std::string*& outNamePtr) {
	if (!actor || reinterpret_cast<uintptr_t>(actor) < 0x10000)
		return false;
	StateVectorComponent* sv = actor->getStateVectorComponent();
	if (!sv)
		return false;
	__try {
		outPos = sv->pos;
		outEyePos = actor->getEyePos();
		outNamePtr = actor->getNameTag();
		return outNamePtr != nullptr;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static bool safeWorldToScreen(ClientInstance* ci, const Vec3<float>& worldPos, Vec2<float>& screenPos) {
	if (!ci)
		return false;
	__try {
		return ci->WorldToScreen(worldPos, screenPos);
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static bool safeGetRuntimeActors(Level* lvl, std::vector<Actor*>& out) {
	if (!lvl || reinterpret_cast<uintptr_t>(lvl) < 0x10000)
		return false;
	out = lvl->getRuntimeActorList();
	return true;
}

void NameTags::onD2DRender() {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (lp == nullptr || Game::clientInstance == nullptr) return;
	Level* lvl = lp->getlevel();
	if (lvl == nullptr) return;
	Vec3<float> lpEyePos, lpPos;
	std::string* lpName = nullptr;
	bool hasLpStateVec = false;
	bool hasLpPos = false;
	hasLpPos = safeReadActorData(lp, lpEyePos, lpPos, lpName);
	hasLpStateVec = (lp->getStateVectorComponent() != nullptr);
	std::vector<Actor*> actors;
	if (!safeGetRuntimeActors(lvl, actors)) return;
	int validCount = 0;
	int renderedCount = 0;
	for (Actor* actor : actors) {
		if (actor == nullptr) continue;
		if (TargetUtil::isTargetValid(actor) || (actor == lp && showSelf)) {
			validCount++;
			Vec3<float> eyePos, actorPos;
			std::string* namePtr = nullptr;
			if (!safeReadActorData(actor, eyePos, actorPos, namePtr)) continue;
			Vec2<float> pos;
			if (safeWorldToScreen(Game::clientInstance, eyePos.add2(0.f, 0.35f, 0.f), pos)) {
				std::string name = *namePtr;

				float textSize = 1.f * tagSize;
				if (dynamicSize && hasLpPos) {
					float distance = lpPos.dist(actorPos);
					float dynamicFactor;
					if (distance <= 1.f) {
						dynamicFactor = 3.f;
					}
					else if (distance >= 4.f) {
						dynamicFactor = 1.0f;
					}
					else {
						dynamicFactor = 3.f - ((distance - 1.f) * (2.0f / 3.f));
					}
					textSize = tagSize * dynamicFactor;
				}

				std::string sanitizedMessage = sanitizex(name);
				if (sanitizedMessage.empty()) continue;
				float textWidth = D2D::getTextWidth(sanitizedMessage, textSize);
				float textHeight = D2D::getTextHeight(sanitizedMessage, textSize);
				float textPadding = 1.f * textSize;
				Vec2<float> textPos = Vec2<float>(pos.x - textWidth / 2.f, pos.y - textHeight / 2.f);
				Vec4<float> rectPos = Vec4<float>(
					textPos.x - textPadding * 3.0f,
					textPos.y - textPadding,
					textPos.x + textWidth + textPadding * 3.0f,
					textPos.y + textHeight + textPadding
				);

				Vec4<float> underlineRect = Vec4<float>(
					rectPos.x,
					rectPos.w - 1.f * textSize,
					rectPos.z,
					rectPos.w
				);

				D2D::fillRectangle(rectPos, UIColor(12, 27, 46, (int)(255 * opacity)));
				if (underline)
					D2D::fillRectangle(underlineRect, UIColor(255, 255, 255, 255));
				D2D::drawText(textPos, sanitizedMessage, UIColor(255, 255, 255, 255), textSize, true);
				renderedCount++;
			}
		}
	}
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
	static int dbgFrame = 0;
	if (++dbgFrame >= 120) {
		dbgFrame = 0;
		if (renderedCount == 0) {
			logF("[NameTags] hasLpStateVec=%d lpName=%d hasLiveMatrices=%d actors=%zu valid=%d rendered=%d",
				hasLpStateVec ? 1 : 0, lpName != nullptr ? 1 : 0, MCR::hasLiveMatrices ? 1 : 0,
				actors.size(), validCount, renderedCount);
		}
	}
#endif
}

int waitForInit = 0;
void NameTags::onMCRender(MinecraftUIRenderContext* renderCtx) {
	LocalPlayer* lp = Game::getLocalPlayer();
	if (lp == nullptr || renderCtx == nullptr) return;
	Level* lvl = lp->getlevel();
	if (lvl == nullptr) return;
	if (waitForInit >= 20) {
		for (Actor* actor : lvl->getRuntimeActorList()) {
			if (actor == nullptr) continue;
			if (TargetUtil::isTargetValid(actor) || (actor == lp && showSelf)) {
				Vec2<float> pos;
				if (MCR::worldToScreen(actor->getEyePos().add2(0.f, 0.85f, 0.f), pos)) {
					std::string* namePtr = actor->getNameTag();
					if (namePtr == nullptr) continue;
					std::string name = *namePtr;
					float textSize = 1.f * tagSize;
					float textWidth = MCR::getTextWidth(name, textSize);
					float textHeight = MCR::getTextHeight(textSize);
					float textPadding = 1.f * textSize;
					Vec2<float> textPos = Vec2<float>(pos.x - textWidth / 2.f, pos.y - textHeight / 2.f);
					Vec4<float> rectPos = Vec4<float>(
						textPos.x - textPadding * 2.f,
						textPos.y - textPadding,
						textPos.x + textWidth + textPadding * 2.f,
						textPos.y + textHeight + textPadding);
					if (showItems) {
						float scale = tagSize * 0.75f;
						float spacing = scale + 15.f;
						int x = 0;
						int y = (int)(rectPos.y - 5.f);
						ItemStack* offhand = actor->getOffhandSlot();
						if (offhand != nullptr && offhand->isValid()) x += (int)(scale * spacing);
						for (int i = 0; i < 4; i++) {
							ItemStack* armor = actor->getArmor(i);
							if (armor != nullptr && armor->isValid()) {
								x += (int)(scale * spacing);
							}
						}
						ItemStack* selected = actor->getCarriedItem();
						if (selected != nullptr && selected->isValid()) x += (int)(scale * spacing);
						float xReal = (rectPos.x + rectPos.z - x) / 2.f;
						if (offhand != nullptr && offhand->isValid()) {
							MCR::drawItem(offhand, Vec2<float>(xReal, (float)y), 1.f, scale);
							if (offhand->mCount > 1) {
								MCR::drawText(Vec2<float>(xReal + 10.f, (float)y + 1.5f), std::to_string((int)offhand->mCount), UIColor(1.f, 1.f, 1.f), scale);
							}
							xReal += scale * spacing;
						}
						for (int i = 0; i < 4; i++) {
							ItemStack* armor = actor->getArmor(i);
							if (armor != nullptr && armor->isValid()) {
								MCR::drawItem(armor, Vec2<float>(xReal, (float)y), 1.f, scale);
								if (armor->mCount > 1) {
									MCR::drawText(Vec2<float>(xReal + 10.f, (float)y + 1.5f), std::to_string((int)armor->mCount), UIColor(1.f, 1.f, 1.f), scale);
								}
								xReal += scale * spacing;
							}
						}
						if (selected != nullptr && selected->isValid()) {
							MCR::drawItem(selected, Vec2<float>(xReal, (float)y), 1.f, scale);
							if (selected->mCount > 1) {
								MCR::drawText(Vec2<float>(xReal + 10.f, (float)y + 1.5f), std::to_string((int)selected->mCount), UIColor(1.f, 1.f, 1.f), scale);
							}
						}
					}
				}
			}
		}
	}
	else waitForInit++;
}