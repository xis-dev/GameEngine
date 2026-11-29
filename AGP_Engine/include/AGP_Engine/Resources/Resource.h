    #pragma once

    #include <cstdint>
#include <filesystem>
#include <utility>

namespace AGPEngine {

    class Resource {

    public:

        Resource() = default;
        virtual ~Resource() = default;

        // Resources are non copyable and only movable
        Resource(const Resource&) = delete;
        Resource& operator=(const Resource&) = delete;

        Resource(Resource&& r) noexcept: m_handle(std::exchange(r.m_handle, Handle::Invalid)){}
        Resource& operator=(Resource&& r) noexcept {
            if (this != &r) {
                destroy();
                m_handle = std::exchange(r.m_handle, Handle::Invalid);
            }
            return *this;
        }

        virtual void destroy() = 0;

        struct Handle {
            // Handles are stored as strings(canonical file location)
            using Identifier = std::string;
            static Handle Invalid;
            static constexpr Identifier InvalidID{};

            bool operator== (const Handle& h) const {
                return id == h.id;
            }

            bool operator!=(const Handle &h) const {
                return !operator==(h);
            }

            operator bool() const {
                return id != InvalidID;
            }

            bool operator!() const {
               return !static_cast<bool>(*this);
            }

            Identifier id{InvalidID};

        };

        const Handle& getHandle() const {return m_handle;}
        bool isValid() const {
            return m_handle != Handle::Invalid;
        }

        virtual Handle loadFromFile(const std::string& file) {
            // TODO: Discuss with Joni over canonical or absolute, low prio
            auto filePath = std::filesystem::absolute(file);
            if (!std::filesystem::exists(filePath)) {
                return Handle::Invalid;
            }

            m_handle = Handle{filePath.string()};
            return m_handle;
        }
    protected:
        Handle m_handle{};
    };

    inline Resource::Handle Resource::Handle::Invalid {InvalidID};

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
    template<>
    struct hash<AGPEngine::Resource::Handle> {
        size_t operator() (const AGPEngine::Resource::Handle& h) const noexcept {
            return std::hash<AGPEngine::Resource::Handle::Identifier>{}(h.id);
        }
    };
}