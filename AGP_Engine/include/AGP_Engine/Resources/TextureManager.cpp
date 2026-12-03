//
// Created by seer on 30/11/26.
//

#include "TextureManager.h"

#include "glad/glad.h"

#include <cstring>
#include <ranges>

#include "stb/stb_rect_pack.h"

using namespace AGPEngine;

ResourceHandle<Texture2D> TextureManager::load(const std::string &file, const LoadDescriptorForT<Texture2D> &desc) {
    auto loadedHandle = ResourceManager::load(file, desc);
    // If loading is attempted and succeeds after an atlas has been built, let it load and rebuild atlas, this makes loading very expensive during runtime
    // Issue warning when loading during gameplay runtime(after atlas has been built)
    if (m_builtAtlasSuccess && loadedHandle.isValid()) {
        std::cerr << "AGP_ENGINE::TEXTURE_MANAGER: Loading resource, likely during gameplay runtime is expensive, try to avoid.\n";
        buildAtlas();
    }
    return loadedHandle;
}

void TextureManager::setTextureSamplerInfo(const ResourceHandle<Texture2D> &handle, const SamplerInfo &info) {
    if (!m_resources.contains(handle)) return;

    auto* tex = m_resources[handle].get();
    tex->m_samplerInfo = info;

    if (info.samplerIsRepeat()) {
        if (m_builtAtlasSuccess) {
            // Rebuild atlas if it already existed and this sprite is now repeat
            buildAtlas();
        }
    }

    glBindTexture(GL_TEXTURE_2D, tex->m_gpuTexture->getHandle());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, SamplerInfo::wrapToGLenum(info.xWrap));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, SamplerInfo::wrapToGLenum(info.yWrap));
    glBindTexture(GL_TEXTURE_2D, 0);
}

void TextureManager::buildAtlas() {
   const int pad = 1;
   std::vector<Texture2D*> packed;
   for (auto& tPtr: m_resources | std::ranges::views::values) {
       // Repeat type textures will not be packed
       if (tPtr->m_samplerInfo.samplerIsRepeat()) continue;

       packed.push_back(tPtr.get());
   }

    std::vector<stbrp_rect> rects(packed.size());
    for (size_t i = 0; i < packed.size(); ++i) {
        rects[i].id = static_cast<int>(i);
        // Add padding on the sides of each image to minimize bleeding
        rects[i].w = packed[i]->m_data.image.width + pad * 2;
        rects[i].h = packed[i]->m_data.image.height + pad * 2;
    }

    // Grow till everything fits
    int size = 512;
    for (;; size *= 2) {
        std::vector<stbrp_node> nodes(size);
        stbrp_context ctx;
        stbrp_init_target(&ctx, size, size, nodes.data(), size);
        if (stbrp_pack_rects(&ctx, rects.data(), (int)rects.size())) break;
    }

    // Fill with magenta since we'll discard in shader
    std::vector<uint8_t> pixels(size * size * 4);
    for (size_t i = 0; i < pixels.size(); i += 4) {
        pixels[i] = 255; pixels[i+1] = 0; pixels[i+2] = 255; pixels[i+3] = 255;
    }

    for (auto& r: rects) {
        Texture2D* t = packed[r.id];
        int x = r.x + pad;
        int y = r.y + pad;
        for (int row = 0; row < t->m_data.image.height; ++row) {
            memcpy(&pixels[((y + row) * size + x) * 4],
                   &t->m_data.image.pixels[row * t->m_data.image.width * 4],
                   t->m_data.image.width * 4);

            t->m_data.region.offset = {float(x) / size, float(y)/ size};
            t->m_data.region.scale = {float(t->m_data.image.width) / size, float(t->m_data.image.height)/size};
        }
    }
    m_textureAtlas = ImageData{
        .width = size,
        .height = size,
        .pixels = std::move(pixels)
    };

    std::shared_ptr<GPUTexture2D> textureAtlas = std::make_shared<GPUTexture2D>();
    textureAtlas->upload(m_textureAtlas);
    if (textureAtlas->getHandle() == GPUResource::InvalidHandle) {
        std::cerr << "AGP_ENGINE::TEXTURE_MANAGER: Failed to build texture atlas for images.\n";
        m_builtAtlasSuccess = false;
        return;
    }
    atlasHandle = textureAtlas->getHandle();
    // Atlas was successfully built, destroy the old texture data on gpu and replace with pointer to atlas
    for (auto* tex: packed) {
        tex->m_gpuTexture.reset();
        tex->m_gpuTexture = textureAtlas;
        // TODO: Clear previous texture data, same as atlas image data, is it really needed? storing 4x of the same textures in ram and vram rn(1 cpu, 1 cpu on atlas, 1 gpu, 1 gpu on atlas)
    }

    m_builtAtlasSuccess = true;
}

bool TextureManager::atlasIsValid() const {
    return m_builtAtlasSuccess;
}
