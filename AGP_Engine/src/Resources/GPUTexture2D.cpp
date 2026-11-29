#include "AGP_Engine/Resources/GPUTexture2D.h"

#include <cstring>
#include <filesystem>
#include <iostream>

#include "glad/glad.h"
#include "stb/stb_image.h"
using namespace AGPEngine;

GPUTexture2D GPUTexture2D::Load(const std::string &file) {

    if (!std::filesystem::exists(file)) {
        std::cerr << "AGP_ENGINE::TEXTURE2D: Failed to locate file: " << file << std::endl;
        // Return an empty(invalid) gpu resource
        return {};
    }

    GPUTexture2D out{};
    glGenTextures(1, &out.m_handle);
    glBindTexture(GL_TEXTURE_2D, out.m_handle);

   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);


    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_R, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    int channels{};
    unsigned char* data = stbi_load(file.c_str(), &out.m_width, &out.m_height, &channels, 4);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, out.m_width, out.m_height, 0, GL_RGBA8, GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);

    return out;
}

void GPUTexture2D::upload(const TextureData &texData) {

    glGenTextures(1, &m_handle);
    glBindTexture(GL_TEXTURE_2D, m_handle);

    // TODO: Configurable parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_R, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texData.width, texData.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, texData.pixels.data());
    glGenerateMipmap(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, 0);

}

void GPUTexture2D::destroy() {
    if (m_handle != InvalidHandle) {
        glDeleteTextures(1, &m_handle);
    }
}

void Texture2D::destroy() {
    if (m_gpuTexture.isValid()) m_gpuTexture.destroy();
}

Resource::Handle Texture2D::loadFromFile(const std::string &file) {

    auto handle = Resource::loadFromFile(file);
    if (!handle) {
        return handle;
    }

    stbi_set_flip_vertically_on_load(true);
    // Want RGBA(4) channel data
    int channels{};
    unsigned char* data = stbi_load(file.c_str(), &m_data.width, &m_data.height, &channels, 4);

    auto dataSize = (size_t)m_data.width * (size_t)m_data.height * 4;

    m_data.pixels.resize(dataSize);
    memcpy(m_data.pixels.data(), data, dataSize);

    stbi_image_free(data);

    // TODO: Im okay with auto uploading for now but ideally id separate then use flags
    m_gpuTexture.upload(m_data);
    if (m_gpuTexture.getHandle() == GPUResource::InvalidHandle) {
        std::cerr << "AGP_ENGINE::TEXTURE_2D: Failed to load texture onto gpu from file: " << file << std::endl;
    }

    return handle;
}
