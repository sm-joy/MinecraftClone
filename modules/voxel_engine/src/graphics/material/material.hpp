#pragma once

#include "shader.hpp"
#include <unordered_map>;

enum class TextureType {

};

class Texture;

class Material {
public:
	Shader shader;
	std::unordered_map<TextureType, Texture> textures;
};