#pragma once

#include <string>
#include <functional>

enum class EventType {
    NONE = 0,

    WINDOW_CLOSE,
    WINDOW_RESIZE,
    WINDOW_FOCUS,

    KEY_PRESS,
    KEY_RELEASE,

    MOUSE_PRESS,
    MOUSE_RELEASE,
    MOUSE_MOVE,
    MOUSE_SCROLL,

    //APP_START,
    //APP_STOP,
    //APP_UPDATE,
    //APP_RENDER,
};


#define EVENT_CLASS_TYPE(type) static EventType getStaticType() { return EventType::type; }\
                                virtual EventType getEventType() const override { return getStaticType(); }\
                                virtual const char* getName() const override { return #type; }


class Event {
public:
    bool handled = false;

    virtual ~Event() = default;
    virtual EventType getEventType() const = 0;
    virtual const char* getName() const = 0;
    virtual std::string toString() const { return getName(); }
};

class EventDispatcher {
    template <typename T>
    using EventHandler = std::function<bool(T&)>;
public:
    EventDispatcher(Event& event) : m_event(event) {}

    template <typename T>
    bool on(EventHandler<T> handler) {
        if (m_event.handled) return false;

        if (m_event.getEventType() == T::getStaticType()) {
            m_event.handled = handler(static_cast<T&>(m_event));
            return true;
        }
        return false;
    }

private:
    Event& m_event;
};