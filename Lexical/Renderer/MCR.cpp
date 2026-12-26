#include "MCR.h"
#include "D2D.h"
#include "../Client/Client.h"
#include "../SDK/Game.h"
#include "../Libs/imgui/imgui.h"
#include <mutex>
#include <cmath>

static std::mutex g_matrixMutex;


BaseActorRenderContext MCR::baseActorRenderCtx;
MinecraftUIRenderContext* MCR::renderCtx = nullptr;
ScreenContext* MCR::screenCtx = nullptr;
ShaderColor* MCR::currentColor = nullptr;
Tessellator* MCR::tessellator = nullptr;
mce::MaterialPtr* MCR::uiMaterial = nullptr;
mce::MaterialPtr* MCR::blendMaterial = nullptr;
Font* MCR::mcFont = nullptr;
Vec3<float> MCR::origin;
float MCR::deltaTime = 0.016f;
glm::mat4 MCR::lastViewMatrix = glm::mat4(1.0f);
glm::mat4 MCR::lastProjMatrix = glm::mat4(1.0f);
bool MCR::hasLiveMatrices = false;
std::vector<MCR::Render3dData> MCR::quad3dRenderList;
std::vector<MCR::Render3dData> MCR::line3dRenderList;

static bool tryReadStackTop(uintptr_t stackAddr, glm::mat4& outMat) {
	if (stackAddr < 0x10000)
		return false;
	__try {
		uintptr_t dequeAddr = stackAddr + 0x08;
		glm::mat4** map = *reinterpret_cast<glm::mat4***>(dequeAddr + 0x00);
		size_t mapSize = *reinterpret_cast<size_t*>(dequeAddr + 0x08);
		size_t off = *reinterpret_cast<size_t*>(dequeAddr + 0x10);
		size_t size = *reinterpret_cast<size_t*>(dequeAddr + 0x18);
		if (!map || reinterpret_cast<uintptr_t>(map) < 0x10000 || mapSize == 0 || size == 0)
			return false;
		size_t idx = (off + size - 1) & (mapSize - 1);
		glm::mat4* top = map[idx];
		if (!top || reinterpret_cast<uintptr_t>(top) < 0x10000)
			return false;
		outMat = *top;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static bool tryCaptureCameraMatrices(ScreenContext* sc, glm::mat4& outView, glm::mat4& outProj) {
	if (!sc || reinterpret_cast<uintptr_t>(sc) < 0x10000)
		return false;
	__try {
		uintptr_t camera = *reinterpret_cast<uintptr_t*>(reinterpret_cast<uintptr_t>(sc) + 0x18);
		if (camera < 0x10000)
			return false;
		return tryReadStackTop(camera + 0x00, outView) && tryReadStackTop(camera + 0x80, outProj);
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

static bool tryReadRealOrigin(LevelRenderer* lr, Vec3<float>& outOrigin) {
	if (!lr || reinterpret_cast<uintptr_t>(lr) < 0x10000)
		return false;
	__try {
		LevelRendererPlayer* lrp = lr->levelRendererPlayer;
		if (!lrp || reinterpret_cast<uintptr_t>(lrp) < 0x10000)
			return false;
		outOrigin = lrp->realOrigin;
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

void MCR::onRenderScreen(MinecraftUIRenderContext* ctx) {
	if (!ctx || !ctx->screenContext || !ctx->clientInstance || !ctx->clientInstance->mcGame)
		return;
	baseActorRenderCtx = BaseActorRenderContext(ctx->screenContext, ctx->clientInstance, ctx->clientInstance->mcGame);
	renderCtx = ctx;
	screenCtx = ctx->screenContext;
	currentColor = ctx->screenContext->currentShaderColor;
	tessellator = ctx->screenContext->tessellator;

	if (uiMaterial == nullptr)
		uiMaterial = mce::MaterialPtr::createMaterial(HashedString("ui_textured_and_glcolor"));

	if (blendMaterial == nullptr)
		blendMaterial = mce::MaterialPtr::createMaterial(HashedString("fullscreen_cube_overlay_blend"));

	mcFont = ctx->clientInstance->mcGame->mcFont;

	ModuleManager::onMCRender(renderCtx);

	MCR::renderCtx->flushText(0.f);
}

static bool isValidMatrix4(const glm::mat4& m) {
	for (int c = 0; c < 4; ++c) {
		for (int r = 0; r < 4; ++r) {
			if (!std::isfinite(m[c][r]))
				return false;
		}
	}
	return fabsf(m[0][0]) > 0.001f && fabsf(m[1][1]) > 0.001f;
}

static bool isValidOriginVec(const Vec3<float>& v) {
	return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z) &&
		fabsf(v.x) < 3.5e7f && fabsf(v.y) < 3.5e7f && fabsf(v.z) < 3.5e7f;
}

static bool isPerspectiveProj(const glm::mat4& p) {
	if (!isValidMatrix4(p))
		return false;
	return fabsf(p[2][3]) > 0.25f || fabsf(p[3][2]) > 0.25f;
}

void MCR::onRenderWorld(LevelRenderer* levelRenderer, ScreenContext* screenContext) {
	ScreenContext* activeSc = screenContext ? screenContext : screenCtx;
	glm::mat4 viewMat{}, projMat{};
	bool gotMats = tryCaptureCameraMatrices(activeSc, viewMat, projMat) && isPerspectiveProj(projMat);
	Vec3<float> newOrigin{};
	bool gotOrig = tryReadRealOrigin(levelRenderer, newOrigin) && isValidOriginVec(newOrigin);

	if (gotMats || gotOrig) {
		std::lock_guard<std::mutex> lock(g_matrixMutex);
		if (gotMats) {
			lastViewMatrix = viewMat;
			lastProjMatrix = projMat;
			hasLiveMatrices = true;
		}
		if (gotOrig) {
			origin = newOrigin;
		}
	}

	quad3dRenderList.clear();
	line3dRenderList.clear();

	if (!levelRenderer || !levelRenderer->levelRendererPlayer || !blendMaterial || !tessellator || !currentColor || !screenCtx)
		return;

	ModuleManager::onLevelRender();

	setColor(mce::Color(1.f, 1.f, 1.f, 1.f));
	if (!quad3dRenderList.empty()) {
		tessellator->begin(VertextFormat::QUAD);
		for (auto& quad3dRenderData : quad3dRenderList) {
			mce::Color mcColor = quad3dRenderData.color.toMCColor();
			tessellator->color(mcColor.r, mcColor.g, mcColor.b, mcColor.a);
			tessellator->vertex(quad3dRenderData.pos.x, quad3dRenderData.pos.y, quad3dRenderData.pos.z);
		}
		MeshHelpers::renderMeshImmediately(screenCtx, tessellator, blendMaterial);
		quad3dRenderList.clear();
	}

	if (!line3dRenderList.empty()) {
		tessellator->begin(VertextFormat::LINE_LIST);
		for (auto& line3dRenderData : line3dRenderList) {
			mce::Color mcColor = line3dRenderData.color.toMCColor();
			tessellator->color(mcColor.r, mcColor.g, mcColor.b, mcColor.a);
			tessellator->vertex(line3dRenderData.pos.x, line3dRenderData.pos.y, line3dRenderData.pos.z);
		}
		MeshHelpers::renderMeshImmediately(screenCtx, tessellator, blendMaterial);
		line3dRenderList.clear();
	}
}

void MCR::setColor(const mce::Color& color) {
	currentColor->color = color;
	currentColor->dirty = true;
}

void MCR::setColor(const UIColor& color) {
	currentColor->color = color.toMCColor();
	currentColor->dirty = true;
}

void MCR::drawText(const Vec2<float>& textPos, const std::string& textStr, const UIColor& color, float textSize) {

	std::string text = textStr;
	mce::Color mcColor = color.toMCColor();

	RectangleArea rect = {};
	rect._x0 = textPos.x;
	rect._x1 = textPos.x;
	rect._y0 = textPos.y;
	rect._y1 = textPos.y;

	TextMeasureData textMeasureData = {};
	textMeasureData.fontSize = textSize;
	textMeasureData.linePadding = 0.f;
	textMeasureData.renderShadow = true;
	textMeasureData.showColorSymbol = false;
	textMeasureData.hideHyphen = false;

	static CaretMeasureData caretMeasureData = {};
	caretMeasureData.position = -1.f;
	caretMeasureData.shouldRender = false;

	renderCtx->drawText(mcFont, &rect, &text, &mcColor, mcColor.a, 0, &textMeasureData, &caretMeasureData);
}

float MCR::getTextWidth(const std::string& textStr, float textSize) {
	std::string text = textStr;
	return renderCtx->getLineLength(mcFont, &text, textSize, false);
}

float MCR::getTextHeight(float textSize) {
	return (9.f * textSize);
}

void MCR::drawQuad(const Vec2<float>& p1, const Vec2<float>& p2, const Vec2<float>& p3, const Vec2<float>& p4, const UIColor& color) {
	setColor(color);
	tessellator->begin(VertextFormat::QUAD, 4);

	tessellator->vertex(p1.x, p1.y, 0.f);
	tessellator->vertex(p2.x, p2.y, 0.f);
	tessellator->vertex(p3.x, p3.y, 0.f);
	tessellator->vertex(p4.x, p4.y, 0.f);

	MeshHelpers::renderMeshImmediately(screenCtx, tessellator, uiMaterial);
}

void MCR::fillRectangle(const Vec4<float>& rect, const UIColor& color) {
	drawQuad(Vec2<float>(rect.x, rect.w), Vec2<float>(rect.z, rect.w), Vec2<float>(rect.z, rect.y), Vec2<float>(rect.x, rect.y), color);
}

/*void MCR::drawItem(const Vec2<float>& pos, ItemStack* itemStack, float scale, bool showDurabilityBar) {
	baseActorRenderCtx.itemRenderer->renderGuiItemNew(&baseActorRenderCtx, itemStack, 0, pos.x, pos.y, 1.f, scale, false);

	if (itemStack->item.get()->isGlint(itemStack)) {
		setColor(mce::Color(1.f, 1.f, 1.f, 1.f));
		baseActorRenderCtx.itemRenderer->renderGuiItemNew(&baseActorRenderCtx, itemStack, 0, pos.x, pos.y, 1.f, scale, true);
	}

	if (showDurabilityBar) {
		Item* item = itemStack->item.get();
		short maxDamage = item->getMaxDamage();
		short damageValue = item->getDamageValue(itemStack->mUserData);
		short durability = maxDamage - damageValue;

		if (maxDamage != 0 && durability != maxDamage) {
			float percent = (float)durability / (float)maxDamage;
			UIColor color = ColorUtil::lerp(UIColor(255, 0, 0), UIColor(0, 255, 0), percent);
			Vec4<float> barRect = Vec4<float>(pos.x + (2.f * scale), pos.y + (13.5f * scale), pos.x + (14.f * scale), pos.y + (15.f * scale));
			Vec4<float> durabilityRect = Vec4<float>(barRect.x, barRect.y, barRect.x + ((barRect.z - barRect.x) * percent), barRect.y + (1.f * scale));

			fillRectangle(barRect, UIColor(0, 0, 0, 255));
			fillRectangle(durabilityRect, color);
		}
	}
}*/
void MCR::drawItem(ItemStack* item, Vec2<float> pos, float opacity, float scale) {
	baseActorRenderCtx.itemRenderer->renderGuiItemNew(&baseActorRenderCtx, item, 0, pos.x, pos.y, opacity, scale, false);
	ItemStackBase* itemBase = (ItemStackBase*)item;
	if (item->item->isGlint(itemBase)) {
		MCR::setColor(mce::Color(1.f, 1.f, 1.f, opacity));
		baseActorRenderCtx.itemRenderer->renderGuiItemNew(&baseActorRenderCtx, item, 0, pos.x, pos.y, opacity, scale, true);
	}
}

void MCR::drawItemDurability(ItemStack* itemStack, Vec2<float> itemPos, float scale, float opacity, int mode) {
	Item* item = itemStack->item.get();
	float maxDamage = item->getMaxDamage();
	float damageValue = item->getDamageValue(itemStack->mUserData);
	float currentDamage = maxDamage - damageValue;
	if (currentDamage == maxDamage) return;
	float percentage = currentDamage / maxDamage * 100;
	float fraction = percentage / 100;
	UIColor durabilityColor = ColorUtil::lerp(UIColor(255, 0, 0), UIColor(0, 255, 0), fraction);
	if (mode == 0 || mode == 2) {
		Vec4<float> barPos = Vec4<float>(itemPos.x + 1.5f * scale, itemPos.y + 14.f * scale, itemPos.x + 15.f * scale, itemPos.y + 16.f * scale);
		Vec4<float> rect = Vec4<float>(barPos.x, barPos.y, barPos.x + ((barPos.z - barPos.x) / 100 * (int)percentage), barPos.w - 1.f * scale);
		MCR::fillRectangle(barPos, UIColor(0.f, 0.f, 0.f));
		MCR::fillRectangle(rect, durabilityColor);
	}
	if (mode == 1 || mode == 2) {
		std::string duraText = std::to_string((int)percentage);
		MCR::drawText(Vec2<float>(itemPos.x + 7.5f, itemPos.y - 6.5f), duraText, durabilityColor, scale);
	}
}

void MCR::drawBox3dFilled(const AABB& aabb, const UIColor& color, const UIColor& lineColor, float scale) {

	Vec3<float> diff{
		aabb.upper.x - aabb.lower.x,
		aabb.upper.y - aabb.lower.y,
		aabb.upper.z - aabb.lower.z
	};


	Vec3<float> newLower{
		aabb.lower.x - MCR::origin.x,
		aabb.lower.y - MCR::origin.y,
		aabb.lower.z - MCR::origin.z
	};

	Vec3<float> vertices[8] = {
		{newLower.x, newLower.y, newLower.z},
		{newLower.x + diff.x, newLower.y, newLower.z},
		{newLower.x, newLower.y, newLower.z + diff.z},
		{newLower.x + diff.x, newLower.y, newLower.z + diff.z},

		{newLower.x, newLower.y + diff.y, newLower.z},
		{newLower.x + diff.x, newLower.y + diff.y, newLower.z},
		{newLower.x, newLower.y + diff.y, newLower.z + diff.z},
		{newLower.x + diff.x, newLower.y + diff.y, newLower.z + diff.z}
	};

	glm::mat4 rotationMatrix = glm::rotate(glm::mat4(scale), 0.f, glm::vec3(1.0f, 1.0f, 1.0f));

	Vec3<float> newLowerReal{
		newLower.x + 0.5f,
		newLower.y + 0.5f,
		newLower.z + 0.5f
	};

	for (int i = 0; i < 8; i++) {
		glm::vec4 rotatedVertex = rotationMatrix * glm::vec4(
			vertices[i].x - newLowerReal.x,
			vertices[i].y - newLowerReal.y,
			vertices[i].z - newLowerReal.z,
			0.0f
		);

		vertices[i] = Vec3<float>(
			rotatedVertex.x + newLowerReal.x,
			rotatedVertex.y + newLowerReal.y,
			rotatedVertex.z + newLowerReal.z
		);
	}

	if (color.a > 0) {
		static uint8_t v[48] = {
			5, 7, 6, 4, 4, 6, 7, 5,
			1, 3, 2, 0, 0, 2, 3, 1,
			4, 5, 1, 0, 0, 1, 5, 4,
			6, 7, 3, 2, 2, 3, 7, 6,
			4, 6, 2, 0, 0, 2, 6, 4,
			5, 7, 3, 1, 1, 3, 7, 5
		};
		for (int i = 0; i < 48; i++)
			quad3dRenderList.push_back(Render3dData(vertices[v[i]], color));
	}

	if (lineColor.a > 0) {
		static auto drawLine = [](const Vec3<float>& start, const Vec3<float>& end, const UIColor& _color) {
			line3dRenderList.push_back(Render3dData(start, _color));
			line3dRenderList.push_back(Render3dData(end, _color));
			};

		// Top square
		drawLine(vertices[4], vertices[5], lineColor);
		drawLine(vertices[5], vertices[7], lineColor);
		drawLine(vertices[7], vertices[6], lineColor);
		drawLine(vertices[6], vertices[4], lineColor);

		// Bottom square
		drawLine(vertices[0], vertices[1], lineColor);
		drawLine(vertices[1], vertices[3], lineColor);
		drawLine(vertices[3], vertices[2], lineColor);
		drawLine(vertices[2], vertices[0], lineColor);

		// Sides
		drawLine(vertices[0], vertices[4], lineColor);
		drawLine(vertices[1], vertices[5], lineColor);
		drawLine(vertices[2], vertices[6], lineColor);
		drawLine(vertices[3], vertices[7], lineColor);
	}
}

static bool tryReadRenderer2670(ClientInstance* ci, glm::mat4& outView, glm::mat4& outProj, Vec3<float>& outOrigin) {
	if (!ci || reinterpret_cast<uintptr_t>(ci) < 0x10000)
		return false;
	__try {
		uintptr_t ciAddr = reinterpret_cast<uintptr_t>(ci);
		uintptr_t mcGame = *reinterpret_cast<uintptr_t*>(ciAddr + 0x1D0);
		if (mcGame < 0x10000)
			return false;
		uintptr_t gameRenderer = *reinterpret_cast<uintptr_t*>(mcGame + 0x1680);
		if (gameRenderer < 0x10000)
			return false;
		outView = *reinterpret_cast<glm::mat4*>(gameRenderer + 0x3C0);
		outProj = *reinterpret_cast<glm::mat4*>(gameRenderer + 0x440);
		uintptr_t lr = *reinterpret_cast<uintptr_t*>(ciAddr + 0x1F0);
		if (lr < 0x10000)
			return false;
		uintptr_t lrp = *reinterpret_cast<uintptr_t*>(lr + 0x488);
		if (lrp < 0x10000)
			return false;
		outOrigin = *reinterpret_cast<Vec3<float>*>(lrp + 0x660);
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

bool MCR::worldToScreenReal(const Vec3<float>& pos, Vec2<float>& out, const Vec2<float>& displaySize) {
	if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(pos.z))
		return false;

	Vec2<float> size = displaySize;
	if (size.x <= 0.f || size.y <= 0.f || !std::isfinite(size.x) || !std::isfinite(size.y)) {
		size = D2D::getWindowSize();
	}
	if (size.x <= 0.f || size.y <= 0.f || !std::isfinite(size.x) || !std::isfinite(size.y))
		return false;

	glm::mat4 viewMat{};
	glm::mat4 projMat{};
	Vec3<float> camOrigin{};
	bool ok = tryReadRenderer2670(Game::clientInstance, viewMat, projMat, camOrigin);
	if (ok) {
		ok = isPerspectiveProj(projMat) && isValidOriginVec(camOrigin);
	}
	if (!ok) {
		std::lock_guard<std::mutex> lock(g_matrixMutex);
		if (!hasLiveMatrices)
			return false;
		viewMat = lastViewMatrix;
		projMat = lastProjMatrix;
		camOrigin = origin;
	}

	if (!isValidOriginVec(camOrigin)) {
		LocalPlayer* lp = Game::getLocalPlayer();
		if (!lp)
			return false;
		camOrigin = lp->getEyePos();
		if (!isValidOriginVec(camOrigin))
			return false;
	}

	if (fabsf(projMat[2][3]) < 0.1f && fabsf(projMat[3][2]) > 0.5f) {
		projMat = glm::transpose(projMat);
		viewMat = glm::transpose(viewMat);
	}

	Vec3<float> rel{
		pos.x - camOrigin.x,
		pos.y - camOrigin.y,
		pos.z - camOrigin.z
	};

	glm::vec4 clip = (projMat * viewMat) * glm::vec4(rel.x, rel.y, rel.z, 1.0f);
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
	static int w2sDbg = 0;
	if (++w2sDbg >= 240) {
		w2sDbg = 0;
		logF("[W2S] ok=%d live=%d orig=(%.1f,%.1f,%.1f) pos=(%.1f,%.1f,%.1f) p00=%.2f p11=%.2f clip=(%.2f,%.2f,%.2f,%.2f) disp=(%.0f,%.0f)",
			ok ? 1 : 0, hasLiveMatrices ? 1 : 0,
			camOrigin.x, camOrigin.y, camOrigin.z,
			pos.x, pos.y, pos.z,
			projMat[0][0], projMat[1][1],
			clip.x, clip.y, clip.z, clip.w,
			size.x, size.y);
	}
#endif
	if (clip.w <= 0.01f)
		return false;

	float ndcX = clip.x / clip.w;
	float ndcY = clip.y / clip.w;
	if (!std::isfinite(ndcX) || !std::isfinite(ndcY))
		return false;
	if (ndcX < -1.2f || ndcX > 1.2f || ndcY < -1.2f || ndcY > 1.2f)
		return false;

	out = Vec2<float>(
		(ndcX + 1.0f) * (0.5f * size.x),
		(1.0f - ndcY) * (0.5f * size.y)
	);
	return true;
}

static glm::mat4 g_frameMvp = glm::mat4(1.0f);
static Vec3<float> g_frameOrigin{};
static Vec2<float> g_frameSize{};
static bool g_frameValid = false;

void MCR::prepareFrameCamera() {
	g_frameValid = false;
	Vec2<float> size = D2D::getWindowSize();
	if (size.x <= 0.f || size.y <= 0.f || !std::isfinite(size.x) || !std::isfinite(size.y))
		return;

	glm::mat4 viewMat{};
	glm::mat4 projMat{};
	Vec3<float> camOrigin{};
	bool ok = tryReadRenderer2670(Game::clientInstance, viewMat, projMat, camOrigin);
	if (ok) {
		ok = isPerspectiveProj(projMat) && isValidOriginVec(camOrigin);
	}
	if (!ok) {
		std::lock_guard<std::mutex> lock(g_matrixMutex);
		if (!hasLiveMatrices)
			return;
		viewMat = lastViewMatrix;
		projMat = lastProjMatrix;
		camOrigin = origin;
	}

	if (!isValidOriginVec(camOrigin)) {
		LocalPlayer* lp = Game::getLocalPlayer();
		if (!lp)
			return;
		camOrigin = lp->getEyePos();
		if (!isValidOriginVec(camOrigin))
			return;
	}

	if (fabsf(projMat[2][3]) < 0.1f && fabsf(projMat[3][2]) > 0.5f) {
		projMat = glm::transpose(projMat);
		viewMat = glm::transpose(viewMat);
	}

	g_frameMvp = projMat * viewMat;
	g_frameOrigin = camOrigin;
	g_frameSize = size;
	g_frameValid = true;
}

bool MCR::projectPoint(const Vec3<float>& pos, Vec2<float>& out) {
	if (!g_frameValid)
		return false;
	if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(pos.z))
		return false;

	glm::vec4 clip = g_frameMvp * glm::vec4(pos.x - g_frameOrigin.x, pos.y - g_frameOrigin.y, pos.z - g_frameOrigin.z, 1.0f);
	if (clip.w <= 0.05f)
		return false;

	float invW = 1.0f / clip.w;
	float ndcX = clip.x * invW;
	float ndcY = clip.y * invW;
	if (!std::isfinite(ndcX) || !std::isfinite(ndcY))
		return false;
	if (ndcX < -1.15f || ndcX > 1.15f || ndcY < -1.15f || ndcY > 1.15f)
		return false;

	out.x = (ndcX + 1.0f) * (0.5f * g_frameSize.x);
	out.y = (1.0f - ndcY) * (0.5f * g_frameSize.y);
	return true;
}

bool MCR::projectTracerTarget(const Vec3<float>& pos, Vec2<float>& out) {
	if (!g_frameValid)
		return false;
	if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(pos.z))
		return false;

	glm::vec4 clip = g_frameMvp * glm::vec4(pos.x - g_frameOrigin.x, pos.y - g_frameOrigin.y, pos.z - g_frameOrigin.z, 1.0f);
	float halfW = 0.5f * g_frameSize.x;
	float halfH = 0.5f * g_frameSize.y;

	if (clip.w > 0.05f) {
		float invW = 1.0f / clip.w;
		float ndcX = clip.x * invW;
		float ndcY = clip.y * invW;
		if (std::isfinite(ndcX) && std::isfinite(ndcY)) {
			float sx = (ndcX + 1.0f) * halfW;
			float sy = (1.0f - ndcY) * halfH;
			if (sx >= 0.f && sx <= g_frameSize.x && sy >= 0.f && sy <= g_frameSize.y) {
				out.x = sx;
				out.y = sy;
				return true;
			}
			float dx = sx - halfW;
			float dy = sy - halfH;
			float scale = 1.0f;
			if (fabsf(dx) > 0.001f) {
				float tx = (halfW - 2.f) / fabsf(dx);
				if (tx < scale) scale = tx;
			}
			if (fabsf(dy) > 0.001f) {
				float ty = (halfH - 2.f) / fabsf(dy);
				if (ty < scale) scale = ty;
			}
			out.x = halfW + dx * scale;
			out.y = halfH + dy * scale;
			return true;
		}
	}

	float dx = -clip.x;
	float dy = clip.y;
	if (!std::isfinite(dx) || !std::isfinite(dy))
		return false;
	if (fabsf(dx) < 0.0001f && fabsf(dy) < 0.0001f) {
		out.x = halfW;
		out.y = g_frameSize.y - 2.f;
		return true;
	}
	float sx = (fabsf(dx) > 0.0001f) ? (halfW - 2.f) / fabsf(dx) : FLT_MAX;
	float sy = (fabsf(dy) > 0.0001f) ? (halfH - 2.f) / fabsf(dy) : FLT_MAX;
	float scale = (sx < sy) ? sx : sy;
	out.x = halfW + dx * scale;
	out.y = halfH + dy * scale;
	return true;
}

bool MCR::worldToScreen(const Vec3<float>& pos, Vec2<float>& out) {
	if (g_frameValid)
		return projectPoint(pos, out);
	return worldToScreenReal(pos, out, D2D::getWindowSize());
}
