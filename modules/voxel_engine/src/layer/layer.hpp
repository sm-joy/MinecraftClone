#pragma once

#include <memory>


class LayerContext;
class Event;

class Layer {
public:
	virtual ~Layer() = default;

	virtual void onAttach() {}
	virtual void onDetach() {}
	virtual void onEvent(LayerContext& context, Event& event) {}
	virtual void onUpdate(LayerContext& context) {}
	virtual void onRender() {}
};