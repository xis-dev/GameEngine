#include "Resources/TextureTypes.h"

#include <stdexcept>

#include "glad/glad.h"

namespace AGPEngine {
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
        return xWrap == WrapType::Repeat ||
               yWrap == WrapType::Repeat ||
               xWrap == WrapType::MirroredRepeat ||
               yWrap == WrapType::MirroredRepeat;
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

    Region Region::RegionFromPixelRectangle(const ImageData& image,
                                            int x, int y,
                                            int width, int height) {
        if (image.width <= 0 || image.height <= 0 || x < 0 || y < 0 ||
            width <= 0 || height <= 0 || x > image.width - width || y > image.height - height) {
            throw std::invalid_argument("Frame must be a positive rectangle inside the texture.");
        }

        return {
            {static_cast<float>(x) / static_cast<float>(image.width),
             static_cast<float>(image.height - y - height) / static_cast<float>(image.height)},
            {static_cast<float>(width) / static_cast<float>(image.width),
             static_cast<float>(height) / static_cast<float>(image.height)}
        };
    }
}
