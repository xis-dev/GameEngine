#include "Resources/Texture2D.h"

#include "Core/Engine.h"

#include <cstring>
#include <filesystem>
#include <iostream>

#include "glad/glad.h"
#include "stb/stb_image.h"
using namespace AGPEngine;

uint32_t SamplerInfo::wrapToGLenum(WrapType wrap) {
    switch (wrap) {
        case WrapType::Repeat:
            return GL_REPEAT;

        case WrapType::MirroredRepeat:
            return GL_MIRRORED_REPEAT;

        case WrapType::ClampToBorder:
            return GL_CLAMP_TO_BORDER;

        case WrapType::ClampToEdge:
            return GL_CLAMP_TO_EDGE;
        default:
            throw std::invalid_argument("AGP_ENGINE: Unsupported wrap type.");
    }
}

bool SamplerInfo::samplerIsRepeat() const {
    return      xWrap == SamplerInfo::WrapType::Repeat ||
                yWrap == SamplerInfo::WrapType::Repeat ||
                xWrap == SamplerInfo::WrapType::MirroredRepeat ||
                yWrap == SamplerInfo::WrapType::MirroredRepeat ;
}

void GPUTexture2D::upload(const ImageData &texData, const SamplerInfo &info) {

    glGenTextures(1, &m_handle);
    glBindTexture(GL_TEXTURE_2D, m_handle);

    // TODO: Configurable parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, static_cast<GLint>(SamplerInfo::wrapToGLenum(info.xWrap)));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, static_cast<GLint>(SamplerInfo::wrapToGLenum(info.yWrap)));

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texData.width, texData.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, texData.pixels.data());
    //glGenerateMipmap(GL_TEXTURE_2D);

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

Region Region::RegionFromPixelRectangle(const ImageData& image, int x, int y, int width, int height) {
    if (image.width <= 0 || image.height <= 0 || x < 0 || y < 0 ||
        width <= 0 || height <= 0 || x > image.width - width || y > image.height - height) {
        throw std::invalid_argument("ParallaxManager frame must be a positive rectangle inside the texture.");
        }

    return {
        {static_cast<float>(x) / static_cast<float>(image.width),
         static_cast<float>(image.height - y - height) / static_cast<float>(image.height)},
        {static_cast<float>(width) / static_cast<float>(image.width),
         static_cast<float>(height) / static_cast<float>(image.height)}
    };
}

void Texture2D::destroy() {
    // Not much to do here
}

size_t ImageData::applyColorKey(const ColorKey& colorKey) {
    size_t keyed = 0;
    for (size_t i = 0; i + 3 < pixels.size(); i += 4) {
        if (colorKey.matches(pixels[i], pixels[i + 1], pixels[i + 2])) {
            pixels[i] = pixels[i + 1] = pixels[i + 2] = pixels[i + 3] = 0;
            ++keyed;
        }
    }
    return keyed;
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

std::shared_ptr<const SpriteSheet> SpriteSheet::Create(ResourceHandle<Texture2D> tex, uint32_t cols, uint32_t rows,
    const glm::vec2 &frameSize) {

    if (!tex) return nullptr;
    auto* texture = AGPEngine::Engine::GetTextureManager()->get(tex);
    if (!texture) return nullptr;

    if (texture->getSamplerInfo().samplerIsRepeat()) {
        std::cerr << "AGP_ENGINE::SPRITESHEET: Cannot generate spritesheet from a texture who's sampler is able to repeat. Consider using ClampToEdge or ClampToBorder.\n";
        return nullptr;
    }

    auto s = std::make_shared<SpriteSheet>();
    s->texture = tex;
    const auto& img = texture->getTextureData().image;
    s->frameSizePx = { float(img.width) / cols, float(img.height) / rows };
    if (frameSize != glm::vec2(-1.0f)) {
        s->frameSizePx = frameSize;
    }
    const glm::vec2 scale{ 1.0f / cols, 1.0f / rows };
    for (int i = 0; i < cols * rows; ++i) {
        const int c = i % cols;
        const int r = i / cols;
        s->frames.push_back({ glm::vec2(c * scale.x, r * scale.y), scale });
    }

    return s;
}

