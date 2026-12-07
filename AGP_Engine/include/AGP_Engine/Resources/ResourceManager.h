#pragma once
#include <concepts>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

#include "Resource.h"
#include "ResourceLoadDescriptor.h"

namespace AGPEngine {

    template <typename T>
    requires std::derived_from<T, Resource<T>>
    class ResourceManager {

    public:
        virtual ~ResourceManager() = default;

        // Templated load descriptor so inheriting managers can have extensions to their descriptor
        // Loading from here should be avoided during game runtime, possible but could be expensive
        virtual ResourceHandle<T> load(const std::string& file, const LoadDescriptorForT<T>& desc);
        T* get(const ResourceHandle<T>& handle)  const {
            auto it = m_resources.find(handle);
            if (it == m_resources.end()) return nullptr;

            return it->second.get();
        }
        // Get resource handle, provided the resource was named prior
        ResourceHandle<T> getHandle(const std::string& name) const;
        // Rename resource with oldName if it exists to newName and return the resource or invalid handle
        ResourceHandle<T> renameResource(const std::string& oldName, const std::string& newName);

    protected:
        // Map of resource locations to the actual object
        std::unordered_map<ResourceHandle<T>, std::unique_ptr<T>> m_resources{};
        std::unordered_map<std::string, ResourceHandle<T>> m_namedResources{};

    private:
        bool m_loadingEnabled{true};
    };

    template<typename T> requires std::derived_from<T, Resource<T>>
    ResourceHandle<T> ResourceManager<T>::load(const std::string &file, const LoadDescriptorForT<T> &desc) {

        auto fileAsHandle = ResourceHandle<T>{file};
        // Return cached resource handle, it already exists and should not be reloaded
        if (m_resources.contains(fileAsHandle) && desc.reloadIfExists == false) {
            return fileAsHandle;
        }

        T out;
        ResourceHandle<T> outHandle = out.loadFromFile(file, desc);
        if (outHandle == ResourceHandle<T>::Invalid) {
            std::cerr << "AGP_ENGINE::RESOURCE_MANAGER: Failed to load file: " << file << "\n";
            return outHandle;
        }

        m_resources[outHandle] = std::make_unique<T>(std::move(out));

        if (!desc.name.empty()) {

            // Name already exists, let it override but issue warning
            if (m_namedResources.contains(desc.name)) {

                std::cerr <<  std::format("AGP_ENGINE::RESOURCE_MANAGER: Found already existing resource with name '{}', while loading resource. "
                                          "Updating resource name to refer to new instance.\n", desc.name);
            }

            m_namedResources[desc.name] = outHandle;
        }

        return outHandle;
    }

    template<typename T> requires std::derived_from<T, Resource<T>>
    ResourceHandle<T> ResourceManager<T>::getHandle(const std::string &name) const{
        auto namedIt = m_namedResources.find(name);
        if (namedIt != m_namedResources.end()) {
            return namedIt->second;
        }
        return ResourceHandle<T>::Invalid;
    }

    template<typename T> requires std::derived_from<T, Resource<T>>
    ResourceHandle<T> ResourceManager<T>::renameResource(const std::string &oldName, const std::string &newName) {
        auto namedIt = m_namedResources.find(oldName);
        if (namedIt != m_namedResources.end()) {
            auto handle = namedIt->second;
            m_namedResources.erase(namedIt);
            // New name may already exist, let it override but issue warning
            if (m_namedResources.contains(newName)) {
                std::cerr <<  std::format("AGP_ENGINE::RESOURCE_MANAGER: Found already existing resource with name '{}', while renaming resource from {} to {}. "
                                          "Updating the new name to refer to previously named resource.\n", oldName, oldName, newName);}

            m_namedResources[newName] = handle;
            return handle;
        }

        std::cerr << "AGP_ENGINE:RESOURCE_MANAGER: Failed to rename resource named '" << oldName << "', could not find resource with that name.\n";
        return ResourceHandle<T>::Invalid;
    }
}
