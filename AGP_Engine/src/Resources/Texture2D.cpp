#include "Resources/Texture2D.h"

#include "Core/Engine.h"

#include <cstring>
#include <filesystem>
#include <iostream>

#include "glad/glad.h"
#include "stb/stb_image.h"
using namespace AGPEngine;

void Texture2D::destroy() {
    // Not much to do here
}

Texture2D::Handle Texture2D::loadFromFile(const std::string &file, const LoadDescriptor &desc) {
    auto handle = Resource<Texture2D>::loadFromFile(file, desc);
    if (!handle) {return handle;}

    stbi_set_flip_vertically_on_load(true);
    // Want RGBA(4) channel data
    int channels{};
    unsigned char* data = stbi_load(file.c_str(), &m_data.image.width, &m_data.image.height, &channels, 4);
    if (!data) {
        std::cerr << "AGP_ENGINE::TEXTURE_2D: Failed to read image: " << file << std::endl;
        return {};
    }


    auto dataSize = (size_t)m_data.image.width * (size_t)m_data.image.height * 4;

    m_data.image.pixels.resize(dataSize);
    memcpy(m_data.image.pixels.data(), data, dataSize);

    stbi_image_free(data);

    m_samplerInfo = desc.sampler;
    if (desc.colorKey.has_value()) m_data.image.applyColorKey(*desc.colorKey);
    // TODO: Im okay with auto uploading for now but ideally id separate then use flags
    m_gpuTexture->upload(m_data.image, m_samplerInfo);
    if (m_gpuTexture->getHandle() == GPUResource::InvalidHandle) {
        std::cerr << "AGP_ENGINE::TEXTURE_2D: Failed to load texture onto gpu from file: " << file << std::endl;
    }

    return handle;
}


const SamplerInfo & Texture2D::getSamplerInfo() const {return m_samplerInfo;}

const TextureData & Texture2D::getTextureData() const {return m_data;}
