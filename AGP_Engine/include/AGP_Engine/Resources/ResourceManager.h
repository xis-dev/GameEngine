#pragma once
#include <concepts>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

#include "Resource.h"
#include "GPUTexture2D.h"

namespace AGPEngine {

    template <typename T>
    requires std::derived_from<T, Resource>
    class ResourceManager {

    public:
        Resource::Handle load(const std::string& file);
        T* get(const Resource::Handle& handle)  const {
            auto it = m_resources.find(handle);
            if (it == m_resources.end()) return nullptr;

            return it->second.get();
        }
    private:
        // Map of resource locations to the actual object
        std::unordered_map<Resource::Handle, std::unique_ptr<T>> m_resources{};
    };

    template<typename T> requires std::derived_from<T, Resource>
    Resource::Handle ResourceManager<T>::load(const std::string &file) {

        T out;
        auto outHandle = out.loadFromFile(file);
        if (outHandle == Resource::Handle::Invalid) return outHandle;

        // Let double load override but issue warning, file could be updated
        if (m_resources.contains(outHandle)) {
            std::cerr << "AGP_ENGINE::RESOURCE_MANAGER: Found previous existing resource while loading: " << file << ". Updating resource with new instance.\n";
        }
        m_resources[outHandle] = std::make_unique<T>(std::move(out));

        return outHandle;

    }

}
