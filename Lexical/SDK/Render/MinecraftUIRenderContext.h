#pragma once
#include "../Core/ClientInstance.h"
#include "ScreenContext.h"

#include "RectangleArea.h"
#include "Font.h"
#include "TextMeasureData.h"
#include "CaretMeasureData.h"
#include "../../Libs/imgui/imgui.h"

class MinecraftUIRenderContext {
public:
	ClientInstance* clientInstance;
	ScreenContext* screenContext;
public:
	virtual ~MinecraftUIRenderContext();
	virtual float getLineLength(Font* font, std::string* str, float textSize, bool showColorSymbol);
	virtual float getTextAlpha();
	virtual void setTextAlpha(float alpha);
	virtual void drawDebugText(RectangleArea* rect, std::string* text, mce::Color* color, float alpha, unsigned int textAlignment, TextMeasureData* textMeasureData, CaretMeasureData* caretMeasureData);
	virtual void drawText(Font* font, RectangleArea* rect, std::string* text, mce::Color* color, float alpha, unsigned int textAlignment, TextMeasureData* textMeasureData, CaretMeasureData* caretMeasureData);
	virtual void flushText(float deltaTime); // 7
	// 1.26.70.3 MinecraftUIRenderContext vtable slots (41 slots total)
	virtual void drawImage(void* textureData, void* pos, void* size, void* uvPos, void* uvSize, bool isColor); // 8
	virtual void drawNineslice(void* textureData, void* ninesliceInfo); // 9
	virtual void flushImages(mce::Color* color, float alpha, void* materialName); // 10
	virtual void _reserved11(); // 11
	virtual void _reserved12(); // 12
	virtual void _reserved13(); // 13
	virtual void _reserved14(); // 14
	virtual void drawRectangle(RectangleArea* rect, mce::Color* color, float alpha, int thickness); // 15
	virtual void fillRectangle(RectangleArea* rect, mce::Color* color, float alpha); // 16
};
