#include "GPUTexture2D.h"

#include "glad/glad.h"

namespace AGPEngine {
    void GPUTexture2D::upload(const ImageData& texData, const SamplerInfo& info) {
        glGenTextures(1, &m_handle);
        glBindTexture(GL_TEXTURE_2D, m_handle);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,
                        static_cast<GLint>(SamplerInfo::wrapToGLenum(info.xWrap)));
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,
                        static_cast<GLint>(SamplerInfo::wrapToGLenum(info.yWrap)));
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texData.width, texData.height,
                     0, GL_RGBA, GL_UNSIGNED_BYTE, texData.pixels.data());
        glBindTexture(GL_TEXTURE_2D, 0);

        m_width = texData.width;
        m_height = texData.height;
    }

    void GPUTexture2D::destroy() {
        if (m_handle != InvalidHandle) {
            glDeleteTextures(1, &m_handle);
            m_handle = InvalidHandle;
        }
    }
}
