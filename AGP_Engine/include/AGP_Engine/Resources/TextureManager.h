#pragma once

#include "AGP_Engine/Resources/ResourceManager.h"
#include "AGP_Engine/Resources/Texture2D.h"

namespace AGPEngine {

class TextureManager: public ResourceManager<Texture2D> {

public:

    // Loads with the manager's default options (see setDefaultColorKey)
    ResourceHandle<Texture2D> load(const std::string& file) { return load(file, m_defaultOptions); }
    // Loads with explicit options, e.g. TextureLoadOptions{.colorKey = ColorKey{255, 0, 255}}
    ResourceHandle<Texture2D> load(const std::string& file, const TextureLoadOptions& options);

    // Colour treated as transparent by every load() that does not pass its own options. Pass nullopt to disable.
    void setDefaultColorKey(std::optional<ColorKey> key) { m_defaultOptions.colorKey = key; }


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
