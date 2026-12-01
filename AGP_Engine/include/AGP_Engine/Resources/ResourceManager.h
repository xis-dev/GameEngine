#pragma once
#include <concepts>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

#include "Resource.h"
#include "Texture2D.h"

namespace AGPEngine {

    template <typename T>
    requires std::derived_from<T, Resource<T>>
    class ResourceManager {

    public:
        // TODO: Resource loading from here should not be possible during game runtime
        ResourceHandle<T> load(const std::string& file);
        T* get(const ResourceHandle<T>& handle)  const {
            auto it = m_resources.find(handle);
            if (it == m_resources.end()) return nullptr;

            return it->second.get();
        }

    protected:
        // Map of resource locations to the actual object
        std::unordered_map<ResourceHandle<T>, std::unique_ptr<T>> m_resources{};

    private:
        bool m_loadingEnabled{true};
    };

    template<typename T> requires std::derived_from<T, Resource<T>>
    ResourceHandle<T> ResourceManager<T>::load(const std::string &file) {

        auto fileAsHandle = ResourceHandle<T>{file};
        // Let double load override but issue warning, file could be updated
        if (m_resources.contains(fileAsHandle)) {
            std::cerr << "AGP_ENGINE::RESOURCE_MANAGER: Found previous existing resource while loading: " << file << ". Updating resource with new instance.\n";
        }

        T out;
        auto outHandle = out.loadFromFile(file);
        if (outHandle == ResourceHandle<T>::Invalid) return outHandle;

        m_resources[outHandle] = std::make_unique<T>(std::move(out));

        return outHandle;

    }


}
