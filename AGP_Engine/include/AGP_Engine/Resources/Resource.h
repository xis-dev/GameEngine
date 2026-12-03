    #pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <utility>

#include "ResourceLoadDescriptor.h"

    namespace AGPEngine {

    template <typename T>
    struct ResourceHandle {
        // Handles are stored as strings(canonical file location)
        using Identifier = std::string;
        static const ResourceHandle Invalid;
        inline static const Identifier InvalidID{};




        ResourceHandle() = default;
        ResourceHandle(const Identifier& identifier) {
            auto absolutePath = std::filesystem::absolute(identifier);
            if (std::filesystem::exists(absolutePath)) {
                id = std::filesystem::canonical(absolutePath).string();
                return;
            }
            id = identifier;
        }

        bool operator== (const ResourceHandle& h) const {
            return id == h.id;
        }

        bool operator!=(const ResourceHandle &h) const {
            return !operator==(h);
        }

        operator bool() const {
            return id != InvalidID;
        }


        bool operator!() const {
            return !static_cast<bool>(*this);
        }

        bool isValid() const {return id != InvalidID;}

        Identifier id{InvalidID};

    };

template <typename T>
inline const ResourceHandle<T> ResourceHandle<T>::Invalid{};

    // Templated to forgo the need for storing "types"
    template <typename T>
    class Resource {

    protected:
        ResourceHandle<T> m_handle{};

    public:
        Resource() = default;
        virtual ~Resource() = default;

        // Resources are non copyable and only movable
        Resource(const Resource&) = delete;
        Resource& operator=(const Resource&) = delete;

        Resource(Resource&& r) noexcept: m_handle(std::exchange(r.m_handle, ResourceHandle<T>::Invalid)){}
        Resource& operator=(Resource&& r) noexcept {
            if (this != &r) {
                destroy();
                m_handle = std::exchange(r.m_handle, ResourceHandle<T>::Invalid);
            }
            return *this;
        }


        virtual void destroy() = 0;


        const ResourceHandle<T>& getHandle() const {return m_handle;}
        bool isValid() const {
            return m_handle != ResourceHandle<T>::Invalid;
        }

        using LoadDescriptor = LoadDescriptorForT<T>;
        virtual ResourceHandle<T> loadFromFile(const std::string& file, const LoadDescriptor& desc) {
            ResourceHandle<T> handle = {file};
            if (!std::filesystem::exists(handle.id)) {
                return ResourceHandle<T>::Invalid;
            }

            m_handle = handle;
            return m_handle;
        }
    };


    // TODO: Not 100% sure on normal cpu based resources so just gpu for now
    class GPUResource {
    public:

        using Handle = uint32_t;
        static constexpr Handle InvalidHandle = UINT32_MAX;

        GPUResource() = default;
        virtual ~GPUResource() = default;

        // Resources are non copyable and only movable
        GPUResource(const GPUResource&) = delete;
        GPUResource& operator=(const GPUResource&) = delete;

        GPUResource(GPUResource&& r) noexcept: m_handle(std::exchange(r.m_handle, InvalidHandle)){}
        GPUResource& operator=(GPUResource&& r) noexcept {
            if (this != &r) {
                destroy();
                m_handle = std::exchange(r.m_handle, InvalidHandle);
            }
            return *this;
        }

        [[nodiscard]] Handle getHandle() const {return m_handle;}
        [[nodiscard]] bool isValid() const {return m_handle != InvalidHandle;}


        virtual void destroy() = 0;

    protected:
        uint32_t m_handle{InvalidHandle};
    };
}

namespace std {
    template<typename T>
    struct hash<AGPEngine::ResourceHandle<T>> {
        size_t operator() (const AGPEngine::ResourceHandle<T>& h) const noexcept {
            return std::hash<typename AGPEngine::ResourceHandle<T>::Identifier>{}(h.id);
        }
    };
}