#pragma once

#include "runtime/core/math/math.h"
#include "runtime/core/meta/reflection/reflection.h"

#include <cassert>
#include <cmath>

namespace Piccolo
{
    REFLECTION_TYPE(Vector2)
    /// 表示二维向量，并提供常用的向量运算。
    CLASS(Vector2, Fields)
    {
        REFLECTION_BODY(Vector2);

    public:
        /// 保存X、Y分量。
        float x {0.f}, y {0.f};

    public:
        /// 构造 Vector2 实例所需的状态。
        Vector2() = default;

        /// 构造 Vector2 实例所需的状态。
        Vector2(float x_, float y_) : x(x_), y(y_) {}

        /// 构造 Vector2 实例所需的状态。
        explicit Vector2(float scaler) : x(scaler), y(scaler) {}

        /// 构造 Vector2 实例所需的状态。
        explicit Vector2(const float v[2]) : x(v[0]), y(v[1]) {}

        /// 构造 Vector2 实例所需的状态。
        explicit Vector2(float* const r) : x(r[0]), y(r[1]) {}

        /// 返回底层连续数据的首地址，供数学运算或图形接口直接访问。
        float* ptr() { return &x; }

        /// 返回底层连续数据的首地址，供数学运算或图形接口直接访问。
        const float* ptr() const { return &x; }

        /// 执行该类型定义的运算，并返回运算结果。
        float operator[](size_t i) const
        {
            assert(i < 2);
            return (i == 0 ? x : y);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        float& operator[](size_t i)
        {
            assert(i < 2);
            return (i == 0 ? x : y);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        bool operator==(const Vector2& rhs) const { return (x == rhs.x && y == rhs.y); }

        /// 执行该类型定义的运算，并返回运算结果。
        bool operator!=(const Vector2& rhs) const { return (x != rhs.x || y != rhs.y); }

        // arithmetic operations
        /// 执行该类型定义的运算，并返回运算结果。
        Vector2 operator+(const Vector2& rhs) const { return Vector2(x + rhs.x, y + rhs.y); }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2 operator-(const Vector2& rhs) const { return Vector2(x - rhs.x, y - rhs.y); }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2 operator*(float scalar) const { return Vector2(x * scalar, y * scalar); }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2 operator*(const Vector2& rhs) const { return Vector2(x * rhs.x, y * rhs.y); }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2 operator/(float scale) const
        {
            assert(scale != 0.0);

            float inv = 1.0f / scale;
            return Vector2(x * inv, y * inv);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2 operator/(const Vector2& rhs) const { return Vector2(x / rhs.x, y / rhs.y); }

        /// 执行该类型定义的运算，并返回运算结果。
        const Vector2& operator+() const { return *this; }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2 operator-() const { return Vector2(-x, -y); }

        // overloaded operators to help Vector2
        /// 执行该类型定义的运算，并返回运算结果。
        friend Vector2 operator*(float scalar, const Vector2& rhs) { return Vector2(scalar * rhs.x, scalar * rhs.y); }

        /// 执行该类型定义的运算，并返回运算结果。
        friend Vector2 operator/(float fScalar, const Vector2& rhs)
        {
            return Vector2(fScalar / rhs.x, fScalar / rhs.y);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        friend Vector2 operator+(const Vector2& lhs, float rhs) { return Vector2(lhs.x + rhs, lhs.y + rhs); }

        /// 执行该类型定义的运算，并返回运算结果。
        friend Vector2 operator+(float lhs, const Vector2& rhs) { return Vector2(lhs + rhs.x, lhs + rhs.y); }

        /// 执行该类型定义的运算，并返回运算结果。
        friend Vector2 operator-(const Vector2& lhs, float rhs) { return Vector2(lhs.x - rhs, lhs.y - rhs); }

        /// 执行该类型定义的运算，并返回运算结果。
        friend Vector2 operator-(float lhs, const Vector2& rhs) { return Vector2(lhs - rhs.x, lhs - rhs.y); }

        // arithmetic updates
        /// 执行该类型定义的运算，并返回运算结果。
        Vector2& operator+=(const Vector2& rhs)
        {
            x += rhs.x;
            y += rhs.y;

            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2& operator+=(float scalar)
        {
            x += scalar;
            y += scalar;

            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2& operator-=(const Vector2& rhs)
        {
            x -= rhs.x;
            y -= rhs.y;

            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2& operator-=(float scalar)
        {
            x -= scalar;
            y -= scalar;

            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2& operator*=(float scalar)
        {
            x *= scalar;
            y *= scalar;

            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2& operator*=(const Vector2& rhs)
        {
            x *= rhs.x;
            y *= rhs.y;

            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2& operator/=(float scalar)
        {
            assert(scalar != 0.0);

            float inv = 1.0f / scalar;

            x *= inv;
            y *= inv;

            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Vector2& operator/=(const Vector2& rhs)
        {
            x /= rhs.x;
            y /= rhs.y;

            return *this;
        }

        /** Returns the length (magnitude) of the vector.
        @warning
        This operation requires a square root and is expensive in
        terms of CPU operations. If you don't need to know the exact
        length (e.g. for just comparing lengths) use squaredLength()
        instead.
        */
        /// 计算并返回向量或四元数的长度。
        float length() const { return std::hypot(x, y); }

        /** Returns the square of the length(magnitude) of the vector.
        @remarks
        This  method is for efficiency - calculating the actual
        length of a vector requires a square root, which is expensive
        in terms of the operations required. This method returns the
        square of the length of the vector, i.e. the same as the
        length but before the square root is taken. Use this if you
        want to find the longest / shortest vector without incurring
        the square root.
        */
        /// 计算并返回长度平方，避免不必要的开方运算。
        float squaredLength() const { return x * x + y * y; }

        /** Returns the distance to another vector.
        @warning
        This operation requires a square root and is expensive in
        terms of CPU operations. If you don't need to know the exact
        distance (e.g. for just comparing distances) use squaredDistance()
        instead.
        */
        /// 计算并返回两点之间的距离。
        float distance(const Vector2& rhs) const { return (*this - rhs).length(); }

        /** Returns the square of the distance to another vector.
        @remarks
        This method is for efficiency - calculating the actual
        distance to another vector requires a square root, which is
        expensive in terms of the operations required. This method
        returns the square of the distance to another vector, i.e.
        the same as the distance but before the square root is taken.
        Use this if you want to find the longest / shortest distance
        without incurring the square root.
        */
        /// 计算并返回两点距离的平方。
        float squaredDistance(const Vector2& rhs) const { return (*this - rhs).squaredLength(); }

        /** Calculates the dot (scalar) product of this vector with another.
        @remarks
        The dot product can be used to calculate the angle between 2
        vectors. If both are unit vectors, the dot product is the
        cosine of the angle; otherwise the dot product must be
        divided by the product of the lengths of both vectors to get
        the cosine of the angle. This result can further be used to
        calculate the distance of a point from a plane.
        @param
        vec Vector with which to calculate the dot product (together
        with this one).
        @returns
        A float representing the dot product value.
        */
        /// 计算并返回两个向量的点积。
        float dotProduct(const Vector2& vec) const { return x * vec.x + y * vec.y; }

        /** Normalizes the vector.
        @remarks
        This method normalizes the vector such that it's
        length / magnitude is 1. The result is called a unit vector.
        @note
        This function will not crash for zero-sized vectors, but there
        will be no changes made to their components.
        @returns The previous length of the vector.
        */

        /// 将当前值归一化为单位长度。
        float normalise()
        {
            float lengh = std::hypot(x, y);

            if (lengh > 0.0f)
            {
                float inv_length = 1.0f / lengh;
                x *= inv_length;
                y *= inv_length;
            }

            return lengh;
        }

        /// 返回 X 分量。
        float getX() const { return x; }
        /// 返回 Y 分量。
        float getY() const { return y; }

        /// 设置x 数据。
        void setX(float value) { x = value; }
        /// 设置y 数据。
        void setY(float value) { y = value; }

        /** Returns a vector at a point half way between this and the passed
        in vector.
        */
        /// 计算并返回两个向量的中点。
        Vector2 midPoint(const Vector2& vec) const { return Vector2((x + vec.x) * 0.5f, (y + vec.y) * 0.5f); }

        /** Returns true if the vector's scalar components are all greater
        that the ones of the vector it is compared against.
        */
        /// 执行该类型定义的运算，并返回运算结果。
        bool operator<(const Vector2& rhs) const { return x < rhs.x && y < rhs.y; }

        /** Returns true if the vector's scalar components are all smaller
        that the ones of the vector it is compared against.
        */
        /// 执行该类型定义的运算，并返回运算结果。
        bool operator>(const Vector2& rhs) const { return x > rhs.x && y > rhs.y; }

        /** Sets this vector's components to the minimum of its own and the
        ones of the passed in vector.
        @remarks
        'Minimum' in this case means the combination of the lowest
        value of x, y and z from both vectors. Lowest is taken just
        numerically, not magnitude, so -1 < 0.
        */
        /// 生成floor 数据。
        void makeFloor(const Vector2& cmp)
        {
            if (cmp.x < x)
                x = cmp.x;
            if (cmp.y < y)
                y = cmp.y;
        }

        /** Sets this vector's components to the maximum of its own and the
        ones of the passed in vector.
        @remarks
        'Maximum' in this case means the combination of the highest
        value of x, y and z from both vectors. Highest is taken just
        numerically, not magnitude, so 1 > -3.
        */
        /// 生成ceil 数据。
        void makeCeil(const Vector2& cmp)
        {
            if (cmp.x > x)
                x = cmp.x;
            if (cmp.y > y)
                y = cmp.y;
        }

        /** Generates a vector perpendicular to this vector (eg an 'up' vector).
        @remarks
        This method will return a vector which is perpendicular to this
        vector. There are an infinite number of possibilities but this
        method will guarantee to generate one of them. If you need more
        control you should use the Quaternion class.
        */
        /// 计算并返回与当前二维向量垂直的向量。
        Vector2 perpendicular(void) const { return Vector2(-y, x); }

        /** Calculates the 2 dimensional cross-product of 2 vectors, which results
        in a single floating point value which is 2 times the area of the triangle.
        */

        /// 计算并返回两个向量的叉积。
        float crossProduct(const Vector2& rhs) const { return x * rhs.y - y * rhs.x; }

        /** Returns true if this vector is zero length. */
        /// 检查向量长度是否接近零。
        bool isZeroLength(void) const
        {
            float sqlen = (x * x) + (y * y);
            return (sqlen < (Float_EPSILON * Float_EPSILON));
        }

        /** As normalise, except that this vector is unaffected and the
        normalised vector is returned as a copy. */
        /// 返回当前值的归一化副本，并保持原值不变。
        Vector2 normalisedCopy(void) const
        {
            Vector2 ret = *this;
            ret.normalise();
            return ret;
        }

        /** Calculates a reflection vector to the plane with the given normal .
        @remarks NB assumes 'this' is pointing AWAY FROM the plane, invert if it is not.
        */
        /// 计算向量关于给定法线的反射方向。
        Vector2 reflect(const Vector2& normal) const
        {
            return Vector2(*this - (2 * this->dotProduct(normal) * normal));
        }

        /// Check whether this vector contains valid values
        /// 检查各分量是否包含非数值结果。
        bool isNaN() const { return Math::isNan(x) || Math::isNan(y); }

        /// 按给定比例在线性空间内插值。
        static Vector2 lerp(const Vector2& lhs, const Vector2& rhs, float alpha) { return lhs + alpha * (rhs - lhs); }

        // special points
        /// 定义所有分量为零的常量。
        static const Vector2 ZERO;
        /// 保存当前对象使用的单位值。
        static const Vector2 UNIT_X;
        /// 保存当前对象使用的单位值。
        static const Vector2 UNIT_Y;
        /// 保存当前对象使用的单位值。
        static const Vector2 NEGATIVE_UNIT_X;
        /// 保存当前对象使用的单位值。
        static const Vector2 NEGATIVE_UNIT_Y;
        /// 保存当前对象使用的单位值。
        static const Vector2 UNIT_SCALE;
    };

} // namespace Piccolo
