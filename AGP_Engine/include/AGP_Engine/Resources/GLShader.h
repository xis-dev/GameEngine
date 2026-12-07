#pragma once

#include <expected>

#include "Resource.h"
#include "AGP_Engine/Utility/Utility.h"
#include "glm/vec3.hpp"
#include "glm/mat4x4.hpp"


namespace AGPEngine {
    // Shader descriptor
    struct ShaderDesc {

        const char* vertexShader{nullptr};
        const char* fragmentShader{nullptr};
        const char* geometryShader{nullptr};
    };

    struct ShaderStage {

        enum class Stage {
            VERTEX,
            FRAGMENT,
            GEOMETRY
        } stage;
    };

    class GLShader: public GPUResource {

    public:
        GLShader() = default;

        GLShader(GLShader&&) = default;
        GLShader& operator=(GLShader&&) = default;

        ~GLShader() override;

        //std::expected<Shader, Error> Create(const ShaderDesc& desc);

        // TODO: Actual shaders as resources, this is a quick ver to get it up
        GLShader(const std::string& vert, const std::string& frag);

        void use() const;

        void destroy() override;


        void setUniform(const std::string& name, int value);
        void setUniform(const std::string& name, float value);
        void setUniform(const std::string& name, const glm::vec2& value);
        void setUniform(const std::string& name, const glm::vec3& value);
        void setUniform(const std::string& name, const glm::mat4& value);

    private:
        static std::expected<std::string, Error<GLShader>> GetShaderSource(const std::string &file);
        // Cache uniform locs so we don't have to query them every time
        std::unordered_map<std::string, int> m_uniformLocations;
    };
}
