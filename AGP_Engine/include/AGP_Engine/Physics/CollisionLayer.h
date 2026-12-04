#pragma once

#include <cstdint>
#include <limits>

namespace AGPEngine {
    enum class CollisionLayer : uint8_t {
        Default = 1 << 0,
        World = 1 << 1,
        Player = 1 << 2,
        Enemy = 1 << 3,
        PlayerProjectile = 1 << 4,
        EnemyProjectile = 1 << 5 ,
        Sensor = 1 << 6
    };

    class CollisionLayerMask {
    public:
        constexpr CollisionLayerMask() = default;
        constexpr CollisionLayerMask(CollisionLayer layer) : m_bits(layerBit(layer)) {}

        [[nodiscard]] static constexpr CollisionLayerMask All() {
            return CollisionLayerMask{std::numeric_limits<uint64_t>::max()};
        }

        [[nodiscard]] static constexpr CollisionLayerMask None() {
            return CollisionLayerMask{0};
        }

        [[nodiscard]] static constexpr CollisionLayerMask FromBits(uint64_t bits) {
            return CollisionLayerMask{bits};
        }

        [[nodiscard]] constexpr bool contains(CollisionLayer layer) const {
            return (m_bits & layerBit(layer)) != 0;
        }

        [[nodiscard]] constexpr uint64_t bits() const { return m_bits; }

        constexpr CollisionLayerMask& operator|=(CollisionLayerMask other) {
            m_bits |= other.m_bits;
            return *this;
        }

        constexpr bool operator==(const CollisionLayerMask&) const = default;

        friend constexpr CollisionLayerMask operator|(CollisionLayerMask lhs, CollisionLayerMask rhs) {
            lhs |= rhs;
            return lhs;
        }

    private:
        explicit constexpr CollisionLayerMask(uint64_t bits) : m_bits(bits) {}

        [[nodiscard]] static constexpr uint64_t layerBit(CollisionLayer layer) {
            const auto index = static_cast<uint8_t>(layer);
            return index < 64 ? uint64_t{1} << index : 0;
        }

        uint64_t m_bits{};
    };

    struct CollisionFilter {
        CollisionLayer layer{CollisionLayer::Default};
        CollisionLayerMask collidesWith{CollisionLayerMask::All()};

        [[nodiscard]] constexpr bool allows(const CollisionFilter& other) const {
            return collidesWith.contains(other.layer) && other.collidesWith.contains(layer);
        }

        bool operator==(const CollisionFilter&) const = default;
    };

    [[nodiscard]] constexpr CollisionLayerMask operator|(CollisionLayer lhs, CollisionLayer rhs) {
        return CollisionLayerMask{lhs} | CollisionLayerMask{rhs};
    }
}
