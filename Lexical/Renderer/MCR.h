#pragma once
#include "../SDK/Render/BaseActorRenderContext.h"
#include "../SDK/Render/MinecraftUIRenderContext.h"
#include "../SDK/Render/ScreenContext.h"
#include "../SDK/Render/Tessellator.h"
#include "../SDK/Render/MeshHelpers.h"

#include "../Utils/Maths.h"
#include "../Utils/ColorUtil.h"

namespace MCR {

	struct Render3dData {
		Vec3<float> pos;
		UIColor color;

		Render3dData(const Vec3<float>& _pos, const UIColor& _color) {
			pos = _pos;
			color = _color;
		}
	};

	extern BaseActorRenderContext baseActorRenderCtx;
	extern MinecraftUIRenderContext* renderCtx;
	extern ScreenContext* screenCtx;
	extern ShaderColor* currentColor;
	extern Tessellator* tessellator;
	extern mce::MaterialPtr* uiMaterial;
	extern mce::MaterialPtr* blendMaterial;
	extern Font* mcFont;
	extern Vec3<float> origin;
	extern float deltaTime;
	extern glm::mat4 lastViewMatrix;
	extern glm::mat4 lastProjMatrix;
	extern bool hasLiveMatrices;
	extern std::vector<Render3dData> quad3dRenderList;
	extern std::vector<Render3dData> line3dRenderList;

	void onRenderScreen(MinecraftUIRenderContext* ctx);
	void onRenderWorld(LevelRenderer* levelRenderer, ScreenContext* screenContext);
	void setColor(const mce::Color& color);
	void setColor(const UIColor& color);
	void drawText(const Vec2<float>& textPos, const std::string& textStr, const UIColor& color, float textSize = 1.f);
	float getTextWidth(const std::string& textStr, float textSize = 1.f);
	float getTextHeight(float textSize = 1.f);
	void drawQuad(const Vec2<float>& p1, const Vec2<float>& p2, const Vec2<float>& p3, const Vec2<float>& p4, const UIColor& color);
	void fillRectangle(const Vec4<float>& rect, const UIColor& color);
	void drawItem(ItemStack* item, Vec2<float> pos, float opacity, float scale);
	void drawItemDurability(ItemStack* item, Vec2<float> itemPos, float scale, float opacity, int mode);
	void drawBox3dFilled(const AABB& aabb, const UIColor& color, const UIColor& lineColor, float scale = 1.0f);

	struct alignas(64) CachedEntity {
		Actor* actor;
		Vec3<float> pos;
		Vec3<float> eyePos;
		AABB box;
		float distSq;
		uint32_t nameHash;
		uint8_t nameLen;
		uint8_t isPlayer;
		uint8_t isLocal;
		char name[64];
	};

	void prepareFrameCamera();
	const CachedEntity* getFrameEntities(size_t& outCount);
	bool hasFrameLocal();
	Vec3<float> getFrameLocalPos();
	Vec3<float> getFrameLocalEye();
	Vec3<float> getFrameOrigin();
	Vec3<float> getFrameForward();
	bool projectSegment3D(const Vec3<float>& worldStart, const Vec3<float>& worldEnd, Vec2<float>& outStart, Vec2<float>& outEnd);
	bool projectPoint(const Vec3<float>& pos, Vec2<float>& out);
	bool projectTracerTarget(const Vec3<float>& pos, Vec2<float>& out);
	bool worldToScreen(const Vec3<float>& pos, Vec2<float>& out);
	bool worldToScreenReal(const Vec3<float>& pos, Vec2<float>& out, const Vec2<float>& displaySize);
}