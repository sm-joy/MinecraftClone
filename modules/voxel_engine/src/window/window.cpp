#include "window.hpp"
#include "../event/event.hpp"

#include <GLFW/glfw3.h>


static void setGLFWCallbacks(GLFWwindow* glfwWindow) {
	glfwSetFramebufferSizeCallback(
		glfwWindow,
		[] (GLFWwindow* glfwWindow, int width, int height) {
			glViewport(0, 0, width, height);
		}
	);

	glfwSetCursorPosCallback(
		glfwWindow,
		[](GLFWwindow* glfwWindow, double xPos, double yPos) {
			Window& window = *((Window*)glfwGetWindowUserPointer(glfwWindow));
		}
	);

	glfwSetWindowCloseCallback(
		glfwWindow,
		[](GLFWwindow* glfwWindow) {
			Window& window = *((Window*)glfwGetWindowUserPointer(glfwWindow));

			WindowCloseEvent event;
			window.win_config.eventCallBack(event);
		}
	);

	glfwSetMouseButtonCallback(
		glfwWindow,
		[](GLFWwindow* glfwWindow, int button, int action, int mods) {
			Window& window = *((Window*)glfwGetWindowUserPointer(glfwWindow));

			switch (action) {
			case GLFW_PRESS: {
				MouseButtonPressedEvent event(button);
				window.win_config.eventCallBack(event);
				break;
			}
			case GLFW_RELEASE: {
				MouseButtonReleasedEvent event(button);
				window.win_config.eventCallBack(event);
				break;
			}
			default:
				break;
			}
		}
	);

	glfwSetKeyCallback(
		glfwWindow,
		[](GLFWwindow* glfwWindow, int key, int scancode, int action, int mods) {
			Window& window = *((Window*)glfwGetWindowUserPointer(glfwWindow));
			switch (action)
			{
			case GLFW_PRESS: case GLFW_REPEAT: {
				KeyPressedEvent event(key, action == GLFW_REPEAT);
				window.win_config.eventCallBack(event);
			}
				break;
			case GLFW_RELEASE: {
				KeyReleasedEvent event(key);
				window.win_config.eventCallBack(event);
				break;
			}
			default:
				break;
			}
		}
	);

	glfwSetScrollCallback(
		glfwWindow,
		[](GLFWwindow* glfwWindow, double xOffset, double yOffset) {
			Window& window = *((Window*)glfwGetWindowUserPointer(glfwWindow));

			MouseScrolledEvent event(xOffset, yOffset);
			window.win_config.eventCallBack(event);
		}
	);

	glfwSetWindowSizeCallback(
		glfwWindow,
		[](GLFWwindow* glfwWindow, int width, int height) {
			Window& window = *((Window*)glfwGetWindowUserPointer(glfwWindow));

			WindowResizeEvent event(width, height);
			window.win_config.eventCallBack(event);
		}
	);
}


Window::Window(const WinConfig& win_config) : m_window(nullptr), win_config(win_config) {
	if (!win_config.title) return;
	if (!(win_config.height > 0 && win_config.width > 0)) return;

	if (!glfwInit()) {
		//log
		return;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	
	glfwWindowHint(GLFW_RESIZABLE, win_config.resizable);

#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, true);
#endif

	m_window = glfwCreateWindow(win_config.width, win_config.height, win_config.title, nullptr, nullptr);
	if (!m_window) {
		//log
		glfwTerminate();
		return;
	}

	glfwMakeContextCurrent(m_window);
	glViewport(0, 0, win_config.width, win_config.height);
	glfwSetWindowUserPointer(m_window, this);

	if (win_config.mode == WindowMode::FULLSCREEN) glfwMaximizeWindow(m_window);
	glfwSwapInterval(win_config.vsync);

	setGLFWCallbacks(m_window);
}
Window::~Window() {
	glfwDestroyWindow(m_window);
	glfwTerminate();
}

void Window::updateConfig(const WinConfig& win_cfg) {
	glfwSetWindowTitle(m_window, win_cfg.title);

	glfwSetWindowSize(m_window, win_cfg.width, win_cfg.height);
	glfwSwapInterval(win_cfg.vsync);

	if (win_cfg.resizable != win_config.resizable) {
		//i'll chack this out later
	}
}

void Window::update() const {
	glfwPollEvents();
	glfwSwapBuffers(m_window);
}

GLFWwindow* Window::getGLFWwindow() const { return m_window; }

bool Window::shouldClose() const { return glfwWindowShouldClose(m_window); }
