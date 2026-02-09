#include "shader.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <glad/glad.h>


#define BUILD_FAILED -1
#define BUILD_OK 0


unsigned int ShaderProgram::active_program_id = INVALID_PROGRAM_ID;




static const char* shaderTypeToString(GLenum shader_type) {
    switch (shader_type) {
    case GL_VERTEX_SHADER: return "Vertex Shader";
    case GL_FRAGMENT_SHADER: return "Fragment Shader";
    case GL_GEOMETRY_SHADER: return "Geometry Shader";
    case GL_TESS_CONTROL_SHADER: return "Tessellation Control Shader";
    case GL_TESS_EVALUATION_SHADER: return "Tessellation Evaluation Shader";
    case GL_COMPUTE_SHADER: return "Compute Shader";
    case GL_NONE: return "No Shader";
    default: return "Unknown Shader Type";
    }
}




ShaderProgram::ShaderProgram()
    :
    m_program_id(INVALID_PROGRAM_ID),
    m_has_vert(false), m_has_frag(false) {
    m_shaders.reserve(2);
}


ShaderProgram::~ShaderProgram() {
    if (m_program_id == INVALID_PROGRAM_ID) return;
    glDeleteProgram(m_program_id);
    m_program_id = INVALID_PROGRAM_ID;


    for (Shader& shader : m_shaders) {
        if (shader.id != INVALID_SHADER_ID)
        {
            glDeleteShader(shader.id);
        }
    }


    m_shaders.clear();
}


void ShaderProgram::addShader(unsigned int shader_type, const char* filepath) {
    if (!filepath) return;
    std::string source_buffer = readFile(filepath);
    if (source_buffer.empty()) return;


    if (shader_type == GL_VERTEX_SHADER) {
        if (m_has_vert) return;
        else m_has_vert = true;
    }

    if (shader_type == GL_FRAGMENT_SHADER) {
        if (m_has_frag) return;
        else m_has_frag = true;
    }


    std::string preprocessed = GLSLPreprocessor::process(filepath);


    m_shaders.push_back(
        Shader(
            shader_type,
            preprocessed
        )
    );





}


unsigned int ShaderProgram::getActiveProgramId() { return active_program_id; }


void ShaderProgram::link() {


    if (!m_has_vert || !m_has_frag) return;


    m_program_id = glCreateProgram();
    for (Shader& shader : m_shaders) {
        glAttachShader(m_program_id, shader.id);
    }
    glLinkProgram(m_program_id);


    if (checkLinkStatus(m_program_id) == BUILD_FAILED) return;


    for (Shader& shader : m_shaders) {
        if (shader.id != INVALID_SHADER_ID)
        {
            glDeleteShader(shader.id);
        }
    }
}


void ShaderProgram::use() const {
    if (m_program_id == active_program_id || m_program_id == INVALID_PROGRAM_ID) return;
    glUseProgram(m_program_id);
    active_program_id = m_program_id;
}


void ShaderProgram::build() {
    for (Shader& shader : m_shaders) {
        if (shader.id == INVALID_SHADER_ID) {
            shader.id = shaderCompile(shader.type, shader.src.c_str());
        }
    }


    link();
}


std::string ShaderProgram::readFile(const char* filepath)
{
    std::ifstream file(filepath);
    if (!file) {
        std::cerr << "Failed to open shader file: " << filepath << '\n';
        return {};
    }


    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}


unsigned int ShaderProgram::shaderCompile(unsigned int shader_type, const char* shader_src)
{
    unsigned int shader_id = glCreateShader(shader_type);
    glShaderSource(shader_id, 1, &shader_src, NULL);
    glCompileShader(shader_id);


    if (checkCompileStatus(shader_id, shader_type) == BUILD_FAILED) return INVALID_SHADER_ID;


    return shader_id;
}


int ShaderProgram::checkCompileStatus(unsigned int shader_id, GLenum shader_type) {
    int success;
    glGetShaderiv(shader_id, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader_id, 512, NULL, infoLog);
        std::cerr << shaderTypeToString(shader_type) << "Shader Compilation Error! Error : " << infoLog << std::endl;
        return BUILD_FAILED;
    }
    return BUILD_OK;
}


int ShaderProgram::checkLinkStatus(unsigned int program_id) {
    int success;
    glGetProgramiv(program_id, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(program_id, 512, NULL, infoLog);
        std::cerr << "Shader Program Link Error! Error: " << infoLog << std::endl;
        return BUILD_FAILED;
    }
    return BUILD_OK;
}


int ShaderProgram::locateUniform(const char* uniform_name) const {
    if (!uniform_name) return INVALID_UNIFORM_LOCATION;
    return glGetUniformLocation(m_program_id, uniform_name);
}
