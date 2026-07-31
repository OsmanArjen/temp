#pragma once
#include "glm/mat4x4.hpp"
#include "entt/entity/fwd.hpp"
namespace roj {
	struct GfxViewContext {entt::entity camera; glm::mat4 projection;};
	void gfxModuleEntry(entt::registry&);
	void gfxSubmitSystem(entt::registry&);
}