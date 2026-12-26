#pragma once
#include "../../Utils/MemoryUtil.h"
#include "../Signatures.hpp"
#include "../World/Actor.h"

class BaseActorRenderContext;

class ActorRenderDispatcher {
public:
	void render(BaseActorRenderContext* entityRenderContext, Actor* entity, Vec3<float>* cameraTargetPos, Vec3<float>* pos, Vec2<float>* rot, bool ignoreLighting) {
		using func_t = void(__thiscall*)(ActorRenderDispatcher*, BaseActorRenderContext*, Actor*, Vec3<float>*, Vec3<float>*, Vec2<float>*, bool);
		static func_t Func = (func_t)Signatures::scanPattern(Signatures::Patterns::ActorRenderDispatcher_ctorCall, Signatures::ResolveMode::CallTarget);
		if (Func)
			Func(this, entityRenderContext, entity, cameraTargetPos, pos, rot, ignoreLighting);
	}

	void render(BaseActorRenderContext* entityRenderContext, Actor* entity, bool ignoreLighting) {
		using func_t = void(__thiscall*)(ActorRenderDispatcher*, BaseActorRenderContext*, Actor*, bool);
		static func_t Func = (func_t)Signatures::scanPattern(Signatures::Patterns::ActorRenderDispatcher_renderFunc, Signatures::ResolveMode::Direct);
		if (Func)
			Func(this, entityRenderContext, entity, ignoreLighting);
	}
};