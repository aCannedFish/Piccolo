#pragma once

#include "runtime/core/math/math.h"
#include "runtime/core/math/vector3.h"
#include "runtime/core/meta/reflection/reflection.h"

namespace Piccolo
{
    REFLECTION_TYPE(Vector4)
    /// 表示四维向量或齐次坐标。
    CLASS(Vector4, Fields)
    {
        REFLECTION_BODY(Vector4);

    public:
        /// 保存X、Y、Z、W分量。
        float x {0.f}, y {0.f}, z {0.f}, w {0.f};

    public:
        /// 构造 Vector4 实例所需的状态。
        Vector4() = default;
        /// 构造 Vector4 实例所需的状态。
        Vector4(float x_, float y_, float z_, float w_) : x {x_}, y {y_}, z {z_}, w {w_} {}
        /// 构造 Vector4 实例所需的状态。
        Vector4(const Vector3& v3, float w_) : x {v3.x}, y {v3.y}, z {v3.z}, w {w_} {}

        /// 构造 Vector4 实例所需的状态。
        explicit Vector4(float coords[4]) : x {coords[0]}, y {coords[1]}, z {coords[2]}, w {coords[3]} {}

        /// 执行该类型定义的运算，并返回运算结果。
        float operator[](size_t i) const
        {
            assert(i < 4);
            return *(&x + i);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        float& operator[](size_t i)
        {
            assert(i < 4);
            return *(&x + i);
        }

        /// Pointer accessor for direct copying
        /// 返回底层连续数据的首地址，供数学运算或图形接口直接访问。
        float* ptr() { return &x; }
        /// Pointer accessor for direct copying
        /// 返回底层连续数据的首地址，供数学运算或图形接口直接访问。
        const float* ptr() const { return &x; }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector4& operator=(float scalar)
        {
            x = scalar;
            y = scalar;
            z = scalar;
            w = scalar;
            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        bool operator==(const Vector4& rhs) const { return (x == rhs.x && y == rhs.y && z == rhs.z && w == rhs.w); }

        /// 执行该类型定义的运算，并返回运算结果。
        bool operator!=(const Vector4& rhs) const { return !(rhs == *this); }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector4 operator+(const Vector4& rhs) const { return Vector4(x + rhs.x, y + rhs.y, z + rhs.z, w + rhs.w); }
        /// 执行该类型定义的运算，并返回运算结果。
        Vector4 operator-(const Vector4& rhs) const { return Vector4(x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w); }
        /// 执行该类型定义的运算，并返回运算结果。
        Vector4 operator*(float scalar) const { return Vector4(x * scalar, y * scalar, z * scalar, w * scalar); }
        /// 执行该类型定义的运算，并返回运算结果。
        Vector4 operator*(const Vector4& rhs) const { return Vector4(rhs.x * x, rhs.y * y, rhs.z * z, rhs.w * w); }
        /// 执行该类型定义的运算，并返回运算结果。
        Vector4 operator/(float scalar) const
        {
            assert(scalar != 0.0);
            return Vector4(x / scalar, y / scalar, z / scalar, w / scalar);
        }
        /// 执行该类型定义的运算，并返回运算结果。
        Vector4 operator/(const Vector4& rhs) const
        {
            assert(rhs.x != 0 && rhs.y != 0 && rhs.z != 0 && rhs.w != 0);
            return Vector4(x / rhs.x, y / rhs.y, z / rhs.z, w / rhs.w);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        const Vector4& operator+() const { return *this; }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector4 operator-() const { return Vector4(-x, -y, -z, -w); }

        /// 执行该类型定义的运算，并返回运算结果。
        friend Vector4 operator*(float scalar, const Vector4& rhs)
        {
            return Vector4(scalar * rhs.x, scalar * rhs.y, scalar * rhs.z, scalar * rhs.w);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        friend Vector4 operator/(float scalar, const Vector4& rhs)
        {
            assert(rhs.x != 0 && rhs.y != 0 && rhs.z != 0 && rhs.w != 0);
            return Vector4(scalar / rhs.x, scalar / rhs.y, scalar / rhs.z, scalar / rhs.w);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        friend Vector4 operator+(const Vector4& lhs, float rhs)
        {
            return Vector4(lhs.x + rhs, lhs.y + rhs, lhs.z + rhs, lhs.w + rhs);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        friend Vector4 operator+(float lhs, const Vector4& rhs)
        {
            return Vector4(lhs + rhs.x, lhs + rhs.y, lhs + rhs.z, lhs + rhs.w);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        friend Vector4 operator-(const Vector4& lhs, float rhs)
        {
            return Vector4(lhs.x - rhs, lhs.y - rhs, lhs.z - rhs, lhs.w - rhs);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        friend Vector4 operator-(float lhs, const Vector4& rhs)
        {
            return Vector4(lhs - rhs.x, lhs - rhs.y, lhs - rhs.z, lhs - rhs.w);
        }

        // arithmetic updates
        /// 执行该类型定义的运算，并返回运算结果。
        Vector4& operator+=(const Vector4& rhs)
        {
            x += rhs.x;
            y += rhs.y;
            z += rhs.z;
            w += rhs.w;
            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector4& operator-=(const Vector4& rhs)
        {
            x -= rhs.x;
            y -= rhs.y;
            z -= rhs.z;
            w -= rhs.w;
            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector4& operator*=(float scalar)
        {
            x *= scalar;
            y *= scalar;
            z *= scalar;
            w *= scalar;
            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector4& operator+=(float scalar)
        {
            x += scalar;
            y += scalar;
            z += scalar;
            w += scalar;
            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector4& operator-=(float scalar)
        {
            x -= scalar;
            y -= scalar;
            z -= scalar;
            w -= scalar;
            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector4& operator*=(const Vector4& rhs)
        {
            x *= rhs.x;
            y *= rhs.y;
            z *= rhs.z;
            w *= rhs.w;
            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector4& operator/=(float scalar)
        {
            assert(scalar != 0.0);

            x /= scalar;
            y /= scalar;
            z /= scalar;
            w /= scalar;
            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector4& operator/=(const Vector4& rhs)
        {
            assert(rhs.x != 0 && rhs.y != 0 && rhs.z != 0);
            x /= rhs.x;
            y /= rhs.y;
            z /= rhs.z;
            w /= rhs.w;
            return *this;
        }

        /** Calculates the dot (scalar) product of this vector with another.
        @param
        vec Vector with which to calculate the dot product (together
        with this one).
        @returns
        A float representing the dot product value.
        */
        /// 计算并返回两个向量的点积。
        float dotProduct(const Vector4& vec) const { return x * vec.x + y * vec.y + z * vec.z + w * vec.w; }

        /// Check whether this vector contains valid values
        /// 检查各分量是否包含非数值结果。
        bool isNaN() const { return Math::isNan(x) || Math::isNan(y) || Math::isNan(z) || Math::isNan(w); }

        // special
        /// 定义所有分量为零的常量。
        static const Vector4 ZERO;
        /// 保存当前对象使用的单位值。
        static const Vector4 UNIT_SCALE;
    };

} // namespace Piccolo
