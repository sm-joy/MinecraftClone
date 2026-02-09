#pragma once
#include <string>
#include <vector>

class ShaderStage {
public:
	unsigned int type;
	std::string src;
};

class Shader {
public:
	unsigned int id = 0;
	std::vector<ShaderStage> stages = {};

};