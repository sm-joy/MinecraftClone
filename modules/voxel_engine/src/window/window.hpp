#pragma once

#include <functional>

class Event;

enum class WindowMode {
	WINDOWED = 0,
	FULLSCREEN,
	BORDERLESS
};

struct WinConfig {
	const char* title;
	int width;
	int height;
	bool resizable;
	bool vsync;
	WindowMode mode = WindowMode::WINDOWED;

	int center_x, center_y;

	std::function<void(Event&)> eventCallBack = [](Event&) {};

	WinConfig(
		const char* title = "Basic Window",
		int width = 800,
		int height = 600,
		bool resizable = false,
		bool vsync = false,
		WindowMode mode = WindowMode::WINDOWED
	) : title(title),
		width(width),
		height(height),
		resizable(resizable),
		vsync(vsync),
		mode(mode) {
		center_x = width / 2;
		center_y = height / 2;
	}
};

struct GLFWwindow;

class Window {
public:
	WinConfig win_config;
	Window(const WinConfig& win_config = WinConfig());
	~Window();

	void updateConfig(const WinConfig& win_cfg);
	void update() const;
	GLFWwindow* getGLFWwindow() const;
	bool shouldClose() const;
private:
	GLFWwindow* m_window;
};
