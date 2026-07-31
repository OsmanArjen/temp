#include <stdexcept>
#include "window.h"
#include "GLFW/glfw3.h"
#define GLFW_EXPOSE_NATIVE_WIN32

#include "GLFW/glfw3native.h"
#include "bgfx/bgfx.h"
#include <bgfx/platform.h>
#include "input.h"
#include "event.h"
#include "entt/entity/registry.hpp"


static void keyCallback(GLFWwindow* window, int key, int scan, int action, int mods) {
	static auto& ctx = *static_cast<entt::registry::context*>(glfwGetWindowUserPointer(window));
	static auto& map = ctx.get<roj::InputState>();
	static auto& queue = ctx.get<roj::Event<roj::Keycode>>();
	map.set(key, action);
	queue.send(roj::InputSymbol{ key }, roj::InputAction{ action });
}

static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
	static auto& ctx = *static_cast<entt::registry::context*>(glfwGetWindowUserPointer(window));
	static auto& map = ctx.get<roj::InputState>();
	static auto& queue = ctx.get<roj::Event<roj::MouseButton>>();
	map.set(button, action);
	queue.send(roj::InputSymbol{ button }, roj::InputAction{ action });
}

namespace roj
{

	void windowEntry(entt::registry& registry) {
		auto& ctx = registry.ctx().get<WindowContext>();
		if (!glfwInit()) {
			throw std::runtime_error("Failed to initialize GLFW");
		}
		GLFWwindow* window = glfwCreateWindow(ctx.size.x, ctx.size.y, ctx.title.c_str(), nullptr, nullptr);
		if (!window) {
			glfwTerminate();
			throw std::runtime_error("Failed to create GLFW window");
		}
		glfwMakeContextCurrent(window);
		auto& winptr = registry.ctx().emplace<GLFWwindow*>(window);
		ctx.alive.connect<+[](GLFWwindow* win) {
			return !glfwWindowShouldClose(win); 
		}>(winptr);

		auto& input = registry.ctx().emplace<InputState>();
		registry.ctx().emplace<Event<MouseButton>>();
		registry.ctx().emplace<Event<Keycode>>();
		glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
		glfwSetWindowUserPointer(window, &registry.ctx());
		glfwSetKeyCallback(window, keyCallback);
		glfwSetMouseButtonCallback(window, mouseButtonCallback);

		bgfx::Init bgfxInit;
		bgfxInit.type = bgfx::RendererType::Vulkan; // Automatically choose a renderer.
		bgfxInit.resolution.width = ctx.size.x;
		bgfxInit.resolution.height = ctx.size.y;
		bgfxInit.resolution.reset = BGFX_RESET_VSYNC;
		bgfxInit.platformData.nwh = glfwGetWin32Window(window);
		bgfx::init(bgfxInit);
		bgfx::setViewRect(0, 0, 0, ctx.size.x, ctx.size.y);
	}

	void windowPreUpdate(entt::registry& registry) {
		glfwPollEvents();
		bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0x303030ff, 1.0f, 0);
		bgfx::touch(0);
	}

	void windowPostUpdate(entt::registry& registry) {
		registry.ctx().get<Event<MouseButton>>().clear();
		registry.ctx().get<Event<Keycode>>().clear();
		bgfx::frame();

	}

	void windowExit(entt::registry& registry) {
		bgfx::shutdown();
		glfwDestroyWindow(registry.ctx().get<GLFWwindow*>());
		glfwTerminate();

	}
	

}