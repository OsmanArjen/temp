#pragma once
#include "entt/entity/fwd.hpp"
#include "glm/vec2.hpp"
#include "event.h"
#include <string>
#include "entt/signal/delegate.hpp"
namespace roj
{
	struct WindowContext {
		glm::ivec2 size;
		std::string title;
		entt::delegate<bool()> alive;
	};

	void windowEntry(entt::registry&);
	void windowPreUpdate(entt::registry&);
	void windowPostUpdate(entt::registry&);
	void windowExit(entt::registry&);
}