#pragma once

#include "event.hpp"


class WindowCloseEvent : public Event {
public:
	WindowCloseEvent() {};
	EVENT_CLASS_TYPE(WINDOW_CLOSE);
};

class WindowResizeEvent : public Event
{
public:
	WindowResizeEvent(uint32_t width, uint32_t height)
		: m_width(width), m_height(height) {
	}

	inline int getWidth() const { return m_width; }
	inline int getHeight() const { return m_height; }

	//log
	//std::string ToString() const override
	//{
	//	return "WindowResizeEvent: {}, {}", m_Width, m_Height;
	//}

	EVENT_CLASS_TYPE(WINDOW_RESIZE);
private:
	int m_width, m_height;
};

