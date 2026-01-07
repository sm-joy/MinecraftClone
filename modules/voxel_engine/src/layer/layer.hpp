#pragma once

#include <memory>


class LayerContext;


class Layer {
public:
	virtual ~Layer() = default;

	virtual void onAttach() {};
	virtual void onDetach() {};
	virtual void onEvent(LayerContext& context) {}
	virtual void onUpdate(LayerContext& context) {}
	virtual void onRender() {}
};