#pragma once

#include <cstdint>
#include <cstddef>
#include <optional>
#include <vector>

#include "AGP_Engine/Resources/ResourceLoadDescriptor.h"
#include "glm/vec2.hpp"
#include "glm/vec4.hpp"

namespace AGPEngine {
    class Texture2D;

    struct ColorKey {
        uint8_t r{255};
        uint8_t g{0};
        uint8_t b{255};
        uint8_t tolerance{8};

        [[nodiscard]] bool matches(uint8_t pr, uint8_t pg, uint8_t pb) const {
            const auto close = [this](uint8_t x, uint8_t y) {
                return (x > y ? x - y : y - x) <= tolerance;
            };
            return close(pr, r) && close(pg, g) && close(pb, b);
        }
    };

    struct ImageData {
        int width{};
        int height{};
        std::vector<uint8_t> pixels{};

        size_t applyColorKey(const ColorKey& colorKey);
        void clearData(bool clearSize = false) {
            pixels.clear();
            if (clearSize) {
                width = 0;
                height = 0;
            }
        }
    };

    struct SamplerInfo {
        enum class WrapType: uint8_t {
            ClampToEdge,
            ClampToBorder,
            Repeat,
            MirroredRepeat
        } xWrap{}, yWrap{};

        static uint32_t wrapToGLenum(WrapType wrap);
        glm::vec4 borderColor{};
        bool samplerIsRepeat() const;
    };

    struct TextureLoadOptions: public ResourceLoadDescriptor {
        TextureLoadOptions(const ResourceLoadDescriptor& basicDescriptor,
                           const std::optional<ColorKey>& key = {},
                           const SamplerInfo& sampler = {})
            : ResourceLoadDescriptor{basicDescriptor}, colorKey{key}, sampler{sampler} {}
        std::optional<ColorKey> colorKey{};
        SamplerInfo sampler{};
        bool cleanCPUDataOnLoad{true};
    };

    template<>
    struct LoadDescriptorFor<Texture2D> { using type = TextureLoadOptions; };

    struct Region {
        glm::vec2 offset;
        glm::vec2 scale;

        static Region RegionFromPixelRectangle(const ImageData& image,
                                               int x, int y,
                                               int width, int height);
    };

    struct TextureData {
        ImageData image{};
        Region region{};
    };
}
