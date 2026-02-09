#pragma once

#include <string>
#include <vector>
#include <type_traits>
#include <unordered_map>


#include "../values/color.hpp"


constexpr int INVALID_SHADER_ID = 0;
constexpr int INVALID_PROGRAM_ID = 0;
constexpr int INVALID_UNIFORM_LOCATION = -1;


struct Shader {
    unsigned int id = INVALID_SHADER_ID;
    unsigned int type = 0;
    std::string src = "";


    Shader() {}

    Shader(unsigned int id, unsigned int type)
        : id(id), type(type) {
    }




    Shader(unsigned int type, std::string& src)
        : type(type), src(src) {
    }
};


class ShaderProgram {
public:
    ShaderProgram();
    ~ShaderProgram();


    void addShader(unsigned int shader_type, const char* filepath);
    static unsigned int getActiveProgramId();
    void use() const;
    void build();


    template<typename T>
    void setUniform(const char* name, T const& value) {
        if (m_program_id == INVALID_PROGRAM_ID) return;
        use();
        int loc = locateUniform(name);
        if (loc == INVALID_UNIFORM_LOCATION) return;
        if constexpr (std::is_same_v<T, float>) {
            glUniform1f(loc, value);
        }
        else if constexpr (std::is_same_v<T, double>) {
            glUniform1d(loc, value);
        }
        else if constexpr (std::is_same_v<T, int>) {
            glUniform1i(loc, value);
        }
        else if constexpr (std::is_same_v<T, bool>) {
            glUniform1i(loc, value ? 1 : 0);
        }
        else if constexpr (std::is_same_v<T, glm::vec2>) {
            glUniform2fv(loc, 1, &value[0]);
        }
        else if constexpr (std::is_same_v<T, glm::vec3>) {
            glUniform3fv(loc, 1, &value[0]);
        }
        else if constexpr (std::is_same_v<T, glm::vec4>) {
            glUniform4fv(loc, 1, &value[0]);
        }
        else if constexpr (std::is_same_v<T, glm::mat2>) {
            glUniformMatrix2fv(loc, 1, GL_FALSE, &value[0][0]);
        }
        else if constexpr (std::is_same_v<T, glm::mat3>) {
            glUniformMatrix3fv(loc, 1, GL_FALSE, &value[0][0]);
        }
        else if constexpr (std::is_same_v<T, glm::mat4>) {
            glUniformMatrix4fv(loc, 1, GL_FALSE, &value[0][0]);
        }
        else if constexpr (std::is_same_v<T, Color>) {
            glm::vec4 vcolor = { color.r, color.g, color.b, color.a };
            glUniform4fv(loc, 1, &vcolor[0]);
        }
        else {
            static_assert(always_false_v<T>,
                "Unsupported type passed to Shader::setUniform");
        }
    }


    template<typename TargetType, typename ValueType>
    void setUniform(const char* name, ValueType const& value) {
        TargetType value = static_cast<TargetType>(value);
        setUniform<TargetType>(name, value);
    }



private:



    std::vector<Shader> m_shaders;
    unsigned int m_program_id;
    bool m_has_vert, m_has_frag;


    std::string readFile(const char* filepath);
    unsigned int shaderCompile(unsigned int shader_type, const char* shader_src);
    int checkCompileStatus(unsigned int shader_id, unsigned int shader_type);
    int checkLinkStatus(unsigned int program_id);
    int locateUniform(const char* uniform_name) const;
    void link();

    template<typename> 
    static constexpr bool always_false_v = false;



    unsigned int vert, frag, compute, geometry;

    static unsigned int active_program_id;
};
