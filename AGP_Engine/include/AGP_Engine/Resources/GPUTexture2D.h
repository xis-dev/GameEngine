#pragma once

#include <string>
#include <vector>
#include <cstdint>

#include "AGP_Engine/Resources/Resource.h"

namespace AGPEngine {

    struct TextureData {
        int width{};
        int height{};
        // May be unneeded, textures will get uploaded but here incase
        std::vector<uint8_t> pixels{};
    };

    class GPUTexture2D: public GPUResource
    {
        // I think we only need to care about bmp loading?(and layouts will never change so 4 channel layout data wise when loading)
        // TODO: Textures will store their location(canonical file path) and will be stored as a map of locations to gpu textures
        // This also uploads but...
        static GPUTexture2D Load(const std::string& file);

    public:
        void upload(const TextureData& texData);

        void destroy() override;

    private:
        int m_width{};
        int m_height{};
    };

    class Texture2D: public Resource {

        GPUTexture2D m_gpuTexture{};

    public:
        Texture2D() = default;

        Texture2D(Texture2D&&) = default;
        Texture2D& operator=(Texture2D&&) =  default;

        void destroy() override;
        Handle loadFromFile(const std::string &file) override;
        const GPUTexture2D& getGPUTex() const {return m_gpuTexture;}

    private:
        TextureData m_data{};
    };

}