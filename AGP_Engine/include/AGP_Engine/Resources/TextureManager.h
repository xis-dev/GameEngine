#pragma once

#include "AGP_Engine/Resources/ResourceManager.h"
#include "AGP_Engine/Resources/Texture2D.h"

namespace AGPEngine {

class TextureManager: public ResourceManager<Texture2D> {

public:
    // Atlas to be built on load
    void buildAtlas();
    bool atlasIsValid() const;
    // TODO: Remove this
    uint32_t atlasHandle{};
private:
    // TODO: Consider whether or not this needs to be freed after
    ImageData m_textureAtlas{};
    bool m_builtAtlasSuccess{};
};

}
