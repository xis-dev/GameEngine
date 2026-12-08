#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <optional>

#include "Texture2D.h"
#include "AGP_Engine/Resources/Resource.h"
#include "glm/vec2.hpp"
#include "glm/vec4.hpp"

namespace AGPEngine {
    class Texture2D;

    struct ColorKey {
        uint8_t r{255};
        uint8_t g{0};
        uint8_t b{255};
        // Largest per channel difference that still counts as the key colour. 0 means an exact match.
        // Using small values like 8->24 for lossy images like JPEG where the key colour is not exactly uniform.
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
        // May be unneeded, textures will get uploaded but here incase
        std::vector<uint8_t> pixels{};

        size_t applyColorKey(const ColorKey& colorKey);
        // Clear the image data from cpu side, granted it's already uploaded
        void clearData(bool clearSize = false) {
            pixels.clear();
            if (clearSize) {
                width = 0;
                height = 0;
            }
        }
    };

    struct SamplerInfo {
        // How to wrap the x(s) and y(t) axis of a texture
        enum class WrapType: uint8_t {
            ClampToEdge,
            ClampToBorder,
            Repeat,
            MirroredRepeat
        } xWrap{}, yWrap{};

        // GLenums are usually defined as unsigned integers
        static uint32_t wrapToGLenum(WrapType wrap);
        // Does nothing unless wrap is set to ClampToBorder
        glm::vec4 borderColor{};

        // Helper texture to know if the sampler is repeat or not
        bool samplerIsRepeat() const;

    };

    class GPUTexture2D: public GPUResource
    {

    public:
        void upload(const ImageData& texData, const SamplerInfo& info ={});

        void destroy() override;

    private:
        int m_width{};
        int m_height{};
    };

    struct TextureLoadOptions: public ResourceLoadDescriptor
    {
        TextureLoadOptions(const ResourceLoadDescriptor& basicDescriptor, const std::optional<ColorKey>& key = {}, const SamplerInfo& sampler = {})
        : ResourceLoadDescriptor{basicDescriptor}, colorKey{key}, sampler{sampler} {}
        std::optional<ColorKey> colorKey{};
        SamplerInfo sampler{};
        bool cleanCPUDataOnLoad{true};
    };

    template<>
    struct LoadDescriptorFor<Texture2D> {using type = TextureLoadOptions;};

    // Region of the texture atlas, or a spritesheet
    struct Region {
        glm::vec2 offset;
        glm::vec2 scale;

        static Region RegionFromPixelRectangle(const ImageData &image, int x, int y, int width, int height);
    };

    struct TextureData {
        ImageData image{};
        Region region{};
    };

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

    struct SpriteSheet {
        ResourceHandle<Texture2D> texture;
        std::vector<Region> frames;
        glm::vec2 frameSizePx;

        static std::shared_ptr<const SpriteSheet> Create(ResourceHandle<Texture2D> tex,
                                                         uint32_t cols, uint32_t rows,
                                                         const glm::vec2& frameSize = glm::vec2(-1.0f));
    };

}
