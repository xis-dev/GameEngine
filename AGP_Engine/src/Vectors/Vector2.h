//
// Created by Joni on 25/11/2026.
//

#include <iosstream>
#pragma once


template<typename T>
        struct  Vector2
    {
        T x, y = 0.0f;

        Vector2() = default;
        Vector2(T x, T y) : x(x), y(y) {}

        Vector2 operator+(const Vector2& rhs) const
        {
            return Vector2(x + rhs.x, y + rhs.y);
        }

        Vector2 operator-(const Vector2& rhs) const
        {
            return Vector2(x - rhs.x, y - rhs.y);
        }

        Vector2 operator*(const Vector2& rhs) const
        {
            return Vector2(x * rhs.x, y * rhs.y);
        }

        Vector2 operator/(const Vector2& rhs) const
        {

            return Vector2(x / rhs.x, y / rhs.y);
        }



    };


