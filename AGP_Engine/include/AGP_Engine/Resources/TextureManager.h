#pragma once

#include "AGP_Engine/Resources/ResourceManager.h"
#include "AGP_Engine/Resources/Texture2D.h"
#include "AGP_Engine/Resources/ResourceLoadDescriptor.h"

namespace AGPEngine {


class TextureManager: public ResourceManager<Texture2D> {

public:

    ResourceHandle<Texture2D> load(const std::string &file, const LoadDescriptorForT<Texture2D> &desc) override;
    void setTextureSamplerInfo(const ResourceHandle<Texture2D>& handle, const SamplerInfo& info);
    // Atlas to be built on load
    void buildAtlas();
    bool atlasIsValid() const;
    uint32_t getAtlasHandle() const;
private:
    // TODO: Consider whether or not this needs to be freed after
    ImageData m_textureAtlas{};
    bool m_builtAtlasSuccess{};
    uint32_t m_atlasHandle{};
};

}