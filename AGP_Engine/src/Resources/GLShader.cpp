#include "Resources/GLShader.h"

#include <expected>
#include <fstream>
#include <sstream>

#include "glad/glad.h"
#include "glm/gtc/type_ptr.hpp"


namespace AGPEngine {
    namespace {
        std::expected<void, std::string> CheckShaderCompilation(GLuint shader, const char* stageName) {
            GLint success{};
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
            if (success == GL_TRUE) {
                return {};
            }

            GLint logLength{};
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
            if (logLength > 1) {
                std::string infoLog(static_cast<size_t>(logLength), '\0');
                glGetShaderInfoLog(shader, logLength, nullptr, infoLog.data());
                return std::unexpected("Failed to compile " + std::string(stageName) +
                                       " shader: " + infoLog);
            }
            return std::unexpected("Failed to compile " + std::string(stageName) + " shader");
        }

        std::expected<void, std::string> CheckProgramLink(GLuint program) {
            GLint success{};
            glGetProgramiv(program, GL_LINK_STATUS, &success);
            if (success == GL_TRUE) {
                return {};
            }

            GLint logLength{};
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
            if (logLength > 1) {
                std::string infoLog(static_cast<size_t>(logLength), '\0');
                glGetProgramInfoLog(program, logLength, nullptr, infoLog.data());
                return std::unexpected("Failed to link shader program: " + infoLog);
            }
            return std::unexpected("Failed to link shader program");
        }
    }

    GLShader::~GLShader() {
        GLShader::destroy();
    }

    std::expected<GLShader, Error<GLShader>> GLShader::Create(const ShaderDesc& desc) {
        if (desc.vertexShader == nullptr) {
            return std::unexpected(Error<GLShader>{.message = "AGP_ENGINE::SHADER: Vertex shader path is null"});
        }
        if (desc.fragmentShader == nullptr) {
            return std::unexpected(Error<GLShader>{.message = "AGP_ENGINE::SHADER: Fragment shader path is null"});
        }

        auto vertSrc = GetShaderSource(desc.vertexShader);
        if (!vertSrc) {
            return std::unexpected(vertSrc.error());
        }

        auto fragSrc = GetShaderSource(desc.fragmentShader);
        if (!fragSrc) {
            return std::unexpected(fragSrc.error());
        }

        GLShader shader;
        shader.m_handle = glCreateProgram();

        GLuint vertID = glCreateShader(GL_VERTEX_SHADER);
        GLuint fragID = glCreateShader(GL_FRAGMENT_SHADER);

        const char* cVertSrc = vertSrc.value().c_str();
        const char* cFragSrc = fragSrc.value().c_str();

        glShaderSource(vertID, 1,  &cVertSrc, nullptr);
        glShaderSource(fragID, 1,  &cFragSrc, nullptr);

        glCompileShader(vertID);
        glCompileShader(fragID);

        auto vertCompiled = CheckShaderCompilation(vertID, "vertex");
        if (!vertCompiled) {
            glDeleteShader(vertID);
            glDeleteShader(fragID);
            glDeleteProgram(shader.m_handle);
            return std::unexpected(Error<GLShader>{.message = "AGP_ENGINE::SHADER: " + vertCompiled.error()});
        }

        auto fragCompiled = CheckShaderCompilation(fragID, "fragment");
        if (!fragCompiled) {
            glDeleteShader(vertID);
            glDeleteShader(fragID);
            glDeleteProgram(shader.m_handle);
            return std::unexpected(Error<GLShader>{.message = "AGP_ENGINE::SHADER: " + fragCompiled.error()});
        }

        glAttachShader(shader.m_handle, vertID);
        glAttachShader(shader.m_handle, fragID);

        glLinkProgram(shader.m_handle);
        auto linkResult = CheckProgramLink(shader.m_handle);
        if (!linkResult) {
            glDeleteShader(vertID);
            glDeleteShader(fragID);
            glDeleteProgram(shader.m_handle);
            return std::unexpected(Error<GLShader>{.message = "AGP_ENGINE::SHADER: " + linkResult.error()});
        }

        glDeleteShader(vertID);
        glDeleteShader(fragID);
        return shader;
    }

    void GLShader::use() const {
        glUseProgram(m_handle);
    }

    void GLShader::destroy() {
        if (m_handle != InvalidHandle) {
            glDeleteProgram(m_handle);
            m_handle = InvalidHandle;
        }

    }

    void GLShader::setUniform(const std::string &name, int value) {
        // Using find so no need to double find(contains is pretty much find without value)
        auto nameIt = m_uniformLocations.find(name);
        if (nameIt == m_uniformLocations.end()) {
            const auto location = glGetUniformLocation(m_handle, name.c_str());
            if (location == -1) {
                std::cerr << "AGP_ENGINE::SHADER: Failed to find uniform location: " << name << "\n";
                return;
            }
            nameIt = m_uniformLocations.emplace(name, location).first;
        }

        glUniform1i(nameIt->second, value);
    }

    void GLShader::setUniform(const std::string &name, float value) {
        // Using find so no need to double find(contains is pretty much find without value)
        auto nameIt = m_uniformLocations.find(name);
        if (nameIt == m_uniformLocations.end()) {
            const auto location = glGetUniformLocation(m_handle, name.c_str());
            if (location == -1) {
                std::cerr << "AGP_ENGINE::SHADER: Failed to find uniform location: " << name << "\n";
                return;
            }
            nameIt = m_uniformLocations.emplace(name, location).first;
        }

        glUniform1f(nameIt->second, value);
    }

    void GLShader::setUniform(const std::string &name, const glm::vec2 &value) {
        // Using find so no need to double find(contains is pretty much find without value)
        auto nameIt = m_uniformLocations.find(name);
        if (nameIt == m_uniformLocations.end()) {
            const auto location = glGetUniformLocation(m_handle, name.c_str());
            if (location == -1) {
                std::cerr << "AGP_ENGINE::SHADER: Failed to find uniform location: " << name << "\n";
                return;
            }
            nameIt = m_uniformLocations.emplace(name, location).first;
        }

        glUniform2f(nameIt->second, value.x, value.y);
    }

    void GLShader::setUniform(const std::string &name, const glm::vec3 &value) {
        // Using find so no need to double find(contains is pretty much find without value)
        auto nameIt = m_uniformLocations.find(name);
        if (nameIt == m_uniformLocations.end()) {
            const auto location = glGetUniformLocation(m_handle, name.c_str());
            if (location == -1) {
                std::cerr << "AGP_ENGINE::SHADER: Failed to find uniform location: " << name << "\n";
                return;
            }
            nameIt = m_uniformLocations.emplace(name, location).first;
        }

        glUniform3f(nameIt->second, value.x, value.y, value.z);
    }

    void GLShader::setUniform(const std::string &name, const glm::mat4 &value) {
        // Using find so no need to double find(contains is pretty much find without value)
        auto nameIt = m_uniformLocations.find(name);
        if (nameIt == m_uniformLocations.end()) {
            const auto location = glGetUniformLocation(m_handle, name.c_str());
            if (location == -1) {
                std::cerr << "AGP_ENGINE::SHADER: Failed to find uniform location: " << name << "\n";
                return;
            }
            nameIt = m_uniformLocations.emplace(name, location).first;
        }

        glUniformMatrix4fv(nameIt->second, 1, GL_FALSE, glm::value_ptr(value));
    }

    std::expected<std::string, Error<GLShader>> GLShader::GetShaderSource(const std::string &file) {
        std::ifstream stream{file};
        if (!stream.is_open()) {
            return std::unexpected(Error<GLShader>{.message = "AGP_ENGINE: Failed to open shader file: " + file});
        }

        std::stringstream outSrc;
        outSrc << stream.rdbuf();
        stream.close();

        return outSrc.str();
    }
}
