#pragma once

#include <string>
#include <memory>

#include "AGP_Engine/Resources/Resource.h"
#include "AGP_Engine/Resources/TextureTypes.h"
#include "../../../src/Resources/GPUTexture2D.h"
#include "AGP_Engine/Resources/SpriteSheet.h"

namespace AGPEngine {
    class Texture2D: public Resource<Texture2D> {
        // Friend tex manager since there's things other classes that should be encapsulated but preferrably not to it
        friend class TextureManager;

        using Handle = ResourceHandle<Texture2D>;
        // Since im using atlasing, non repeat textures can have the same uploaded gpu texture, lest their wrap mode is repeat
        std::shared_ptr<GPUTexture2D> m_gpuTexture{std::make_shared<GPUTexture2D>()};

    public:
        Texture2D() = default;

        Texture2D(Texture2D&&) = default;
        Texture2D& operator=(Texture2D&&) =  default;

        void destroy() override;
        Handle loadFromFile(const std::string &file, const LoadDescriptor &desc) override;
        [[nodiscard]] const GPUTexture2D& getGPUTex() const {return *m_gpuTexture;}

        [[nodiscard]] const SamplerInfo& getSamplerInfo() const;
        [[nodiscard]] const TextureData& getTextureData() const;

    private:
        TextureData m_data{};
        SamplerInfo m_samplerInfo{};
    };
}
