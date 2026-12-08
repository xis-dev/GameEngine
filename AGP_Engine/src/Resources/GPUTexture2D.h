#pragma once

#include "AGP_Engine/Resources/Resource.h"
#include "AGP_Engine/Resources/TextureTypes.h"

namespace AGPEngine {
    class GPUTexture2D: public GPUResource {
    public:
        void upload(const ImageData& texData, const SamplerInfo& info = {});
        void destroy() override;

    private:
        int m_width{};
        int m_height{};
    };
}
