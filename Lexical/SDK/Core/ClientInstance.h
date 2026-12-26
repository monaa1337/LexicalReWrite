#pragma once
#include "../../Utils/MemoryUtil.h"
#include "../World/Level/BlockSource.h"
#include "../World/LocalPlayer.h"
#include "../Render/LevelRenderer.h"
#include "MinecraftGame.h"
#include "Minecraft.h"
#include "GuiData.h"
#include "ClientHMDState.h"
#include "mce.h"
#include "../Offsets.hpp"
namespace MCR {
	extern bool hasLiveMatrices;
	bool worldToScreenReal(const Vec3<float>& pos, Vec2<float>& out, const Vec2<float>& displaySize);
}
struct GLMatrix {
public:
	float matrix[16];
	float matrix_nest[4][4];

	GLMatrix* correct() {
		GLMatrix* newMatPtr = new GLMatrix;

		for (int i = 0; i < 4; i++) {
			newMatPtr->matrix[i * 4 + 0] = matrix[0 + i];
			newMatPtr->matrix[i * 4 + 1] = matrix[4 + i];
			newMatPtr->matrix[i * 4 + 2] = matrix[8 + i];
			newMatPtr->matrix[i * 4 + 3] = matrix[12 + i];
		}
		return newMatPtr;
	};

	bool OWorldToScreen(Vec3<float> origin, Vec3<float> pos, Vec2<float>& screen, Vec2<float>& fov, Vec2<float>& displaySize) const
	{
		pos = Vec3<float>(
			pos.x - origin.x,
			pos.y - origin.y,
			pos.z - origin.z
		);


		/*float x = transformDot(0, pos);
		float y = transformDot(1, pos);
		float z = transformDot(2, pos);*/

		float x = transformx(pos);
		float y = transformy(pos);
		float z = transformz(pos);

		if (z > 0)
			return false;

		float mX = (float)displaySize.x / 2.0F;
		float mY = (float)displaySize.y / 2.0F;

		screen.x = mX + (mX * x / -z * fov.x);
		screen.y = mY - (mY * y / -z * fov.y);

		return true;
	}

	float transformDot(int index, const Vec3<float>& p) const {
		return p.x * matrix[index * 4 + 0] +
			p.y * matrix[index * 4 + 1] +
			p.z * matrix[index * 4 + 2] +
			matrix[index * 4 + 3];
	}

	__forceinline float transformx(const Vec3<float>& p) const {
		return p.x * matrix[0] + p.y * matrix[4] + p.z * matrix[8] + matrix[12];
	}

	__forceinline float transformy(const Vec3<float>& p) const {
		return p.x * matrix[1] + p.y * matrix[5] + p.z * matrix[9] + matrix[13];
	}

	__forceinline float transformz(const Vec3<float>& p) const {
		return p.x * matrix[2] + p.y * matrix[6] + p.z * matrix[10] + matrix[14];
	}
};


class ClientInstance {
public:
	CLASS_MEMBER(MinecraftGame*, mcGame, Offsets::ClientInstance::mcGame);
	CLASS_MEMBER(Minecraft*, minecraft, Offsets::ClientInstance::minecraft);
	CLASS_MEMBER(GuiData*, guiData, Offsets::ClientInstance::guiData);
public:
	ClientHMDState* getHMDState() {
		return reinterpret_cast<ClientHMDState*>((uintptr_t)this + Offsets::ClientInstance::hmdState);
	}
	BlockSource* getRegion() {
		return MemoryUtil::CallVFunc<Offsets::ClientInstance::vtGetRegion, BlockSource*>(this);
	}

	LocalPlayer* getLocalPlayer() {
		return MemoryUtil::CallVFunc<Offsets::ClientInstance::vtGetLocalPlayer, LocalPlayer*>(this);
	}

	GuiData* getGuiData() {
		return MemoryUtil::CallVFunc<Offsets::ClientInstance::vtGetGuiData, GuiData*>(this);
	}

	void playUI(std::string str, float a1, float a2) {
		if (this == nullptr)
			return;
		MemoryUtil::CallVFunc<Offsets::ClientInstance::vtPlayUI, void>(this, str, a1, a2);
	}

	GLMatrix* getbadrefdef() {
		return (GLMatrix*)((uintptr_t)(this) + Offsets::ClientInstance::badRefDef);
	}

	static bool tryReadOrigin(ClientInstance* ci, Vec3<float>& outOrigin) {
		if (!ci)
			return false;
		__try {
			LevelRenderer* lr = ci->getLevelRenderer();
			if (!lr || reinterpret_cast<uintptr_t>(lr) < 0x10000)
				return false;
			LevelRendererPlayer* lrp = lr->levelRendererPlayer;
			if (!lrp || reinterpret_cast<uintptr_t>(lrp) < 0x10000)
				return false;
			outOrigin = lrp->Origin;
			return true;
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			return false;
		}
	}

	inline bool WorldToScreen(Vec3<float> pos, Vec2<float>& screen)
	{
		GuiData* gd = getguiData();
		Vec2<float> displaySize = gd ? gd->windowSizeReal : Vec2<float>(0.f, 0.f);
		return MCR::worldToScreenReal(pos, screen, displaySize);
	}
	Vec2<float> getFov() {
		Vec2<float> fov;
		fov.x = *(float*)(reinterpret_cast<uintptr_t>(this) + Offsets::ClientInstance::fovX);
		fov.y = *(float*)(reinterpret_cast<uintptr_t>(this) + Offsets::ClientInstance::fovY);
		return fov;
	}

	LevelRenderer* getLevelRenderer() {
		return *reinterpret_cast<LevelRenderer**>(reinterpret_cast<uintptr_t>(this) + Offsets::ClientInstance::levelRenderer);
	}

	void grabMouse() {
		MemoryUtil::CallVFunc<Offsets::ClientInstance::vtGrabCursor, void>(this);
	}

	void releasebMouse() {
		MemoryUtil::CallVFunc<Offsets::ClientInstance::vtReleaseCursor, void>(this);
	}
};
