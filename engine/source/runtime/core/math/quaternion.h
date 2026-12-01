#pragma once

#include "runtime/core/math/math.h"
#include "runtime/core/meta/reflection/reflection.h"

#include <cassert>

namespace Piccolo
{
    /// 表示三阶矩阵，主要用于三维旋转与线性变换。
    class Matrix3x3;
    /// 表示三维向量，并提供长度、方向和几何运算。
    class Vector3;

    REFLECTION_TYPE(Quaternion)
    /// 表示三维旋转四元数，并提供旋转插值和转换操作。
    CLASS(Quaternion, Fields)
    {
        REFLECTION_BODY(Quaternion);

    public:
        /// 保存X、Y、Z分量。
        float w {1.f}, x {0.f}, y {0.f}, z {0.f};

    public:
        /// 构造 Quaternion 实例所需的状态。
        Quaternion() = default;
        /// 构造 Quaternion 实例所需的状态。
        Quaternion(float w_, float x_, float y_, float z_) : w {w_}, x {x_}, y {y_}, z {z_} {}

        /// Construct a quaternion from a rotation matrix
        /// 构造 Quaternion 实例所需的状态。
        explicit Quaternion(const Matrix3x3& rot) { this->fromRotationMatrix(rot); }
        /// Construct a quaternion from an angle/axis
        /// 构造 Quaternion 实例所需的状态。
        Quaternion(const Radian& angle, const Vector3& axis) { this->fromAngleAxis(angle, axis); }
        /// Construct a quaternion from 3 orthonormal local axes
        /// 构造 Quaternion 实例所需的状态。
        Quaternion(const Vector3& xaxis, const Vector3& yaxis, const Vector3& zaxis)
        {
            this->fromAxes(xaxis, yaxis, zaxis);
        }

        /// Pointer accessor for direct copying
        /// 返回底层连续数据的首地址，供数学运算或图形接口直接访问。
        float* ptr() { return &w; }

        /// Pointer accessor for direct copying
        /// 返回底层连续数据的首地址，供数学运算或图形接口直接访问。
        const float* ptr() const { return &w; }

        /// 根据输入设置旋转。
        void fromRotationMatrix(const Matrix3x3& rotation);
        /// 转换旋转。
        void toRotationMatrix(Matrix3x3 & rotation) const;
        /// 转换旋转。
        void toRotationMatrix(Matrix4x4 & rotation) const;

        /// 根据输入设置角度。
        void fromAngleAxis(const Radian& angle, const Vector3& axis);

        /// 返回角度。
        static Quaternion getQuaternionFromAngleAxis(const Radian& angle, const Vector3& axis);

        /// 根据输入设置方向。
        void fromDirection(const Vector3& direction, const Vector3& up_direction);

        /// 返回方向。
        static Quaternion getQuaternionFromDirection(const Vector3& direction, const Vector3& up_direction);

        /// 转换角度。
        void toAngleAxis(Radian & angle, Vector3 & axis) const;

        /** Constructs the quaternion using 3 axes, the axes are assumed to be orthonormal
            @See FromAxes
        */
        /// 根据输入设置axes 数据。
        void fromAxes(const Vector3& x_axis, const Vector3& y_axis, const Vector3& z_axis);
        /** Gets the 3 orthonormal axes defining the quaternion. @See FromAxes */
        /// 转换axes 数据。
        void toAxes(Vector3 & x_axis, Vector3 & y_axis, Vector3 & z_axis) const;

        /** Returns the X orthonormal axis defining the quaternion. Same as doing
            xAxis = Vector3::UNIT_X * this. Also called the local X-axis
        */
        /// 计算并返回旋转后的局部 X 轴方向。
        Vector3 xAxis() const;

        /** Returns the Y orthonormal axis defining the quaternion. Same as doing
            yAxis = Vector3::UNIT_Y * this. Also called the local Y-axis
        */
        /// 计算并返回旋转后的局部 Y 轴方向。
        Vector3 yAxis() const;

        /** Returns the Z orthonormal axis defining the quaternion. Same as doing
            zAxis = Vector3::UNIT_Z * this. Also called the local Z-axis
        */
        /// 计算并返回旋转后的局部 Z 轴方向。
        Vector3 zAxis() const;

        /// 执行该类型定义的运算，并返回运算结果。
        Quaternion operator+(const Quaternion& rhs) const
        {
            return Quaternion(w + rhs.w, x + rhs.x, y + rhs.y, z + rhs.z);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Quaternion operator-(const Quaternion& rhs) const
        {
            return Quaternion(w - rhs.w, x - rhs.x, y - rhs.y, z - rhs.z);
        }

        /// 计算当前四元数与另一个四元数的乘积。
        Quaternion mul(const Quaternion& rhs) const { return (*this) * rhs; }
        /// 执行该类型定义的运算，并返回运算结果。
        Quaternion operator*(const Quaternion& rhs) const;

        /// 执行该类型定义的运算，并返回运算结果。
        Quaternion operator*(float scalar) const { return Quaternion(w * scalar, x * scalar, y * scalar, z * scalar); }

        //// rotation of a vector by a quaternion
        /// 执行该类型定义的运算，并返回运算结果。
        Vector3 operator*(const Vector3& rhs) const;

        /// 执行该类型定义的运算，并返回运算结果。
        Quaternion operator/(float scalar) const
        {
            assert(scalar != 0.0f);
            return Quaternion(w / scalar, x / scalar, y / scalar, z / scalar);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        friend Quaternion operator*(float scalar, const Quaternion& rhs)
        {
            return Quaternion(scalar * rhs.w, scalar * rhs.x, scalar * rhs.y, scalar * rhs.z);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        Quaternion operator-() const { return Quaternion(-w, -x, -y, -z); }

        /// 执行该类型定义的运算，并返回运算结果。
        bool operator==(const Quaternion& rhs) const
        {
            return (rhs.x == x) && (rhs.y == y) && (rhs.z == z) && (rhs.w == w);
        }

        /// 执行该类型定义的运算，并返回运算结果。
        bool operator!=(const Quaternion& rhs) const
        {
            return (rhs.x != x) || (rhs.y != y) || (rhs.z != z) || (rhs.w != w);
        }

        /// Check whether this quaternion contains valid values
        /// 检查各分量是否包含非数值结果。
        bool isNaN() const { return Math::isNan(x) || Math::isNan(y) || Math::isNan(z) || Math::isNan(w); }

        /// 返回 X 分量。
        float getX() const { return x; }
        /// 返回 Y 分量。
        float getY() const { return y; }
        /// 返回 Z 分量。
        float getZ() const { return z; }
        /// 返回 W 分量。
        float getW() const { return w; }

        // functions of a quaternion
        /// 计算并返回两个值的点积。
        float dot(const Quaternion& rkQ) const { return w * rkQ.w + x * rkQ.x + y * rkQ.y + z * rkQ.z; }

        /// 计算并返回向量或四元数的长度。
        float length() const { return std::sqrt(w * w + x * x + y * y + z * z); }

        /// Normalizes this quaternion, and returns the previous length
        /// 将当前值归一化为单位长度。
        void normalise(void)
        {
            float factor = 1.0f / this->length();
            *this        = *this * factor;
        }

        /// 计算并返回当前变换或数值的逆。
        Quaternion inverse() const // apply to non-zero quaternion
        {
            float norm = w * w + x * x + y * y + z * z;
            if (norm > 0.0)
            {
                float inv_norm = 1.0f / norm;
                return Quaternion(w * inv_norm, -x * inv_norm, -y * inv_norm, -z * inv_norm);
            }
            else
            {
                // return an invalid result to flag the error
                return ZERO;
            }
        }

        /** Calculate the local roll element of this quaternion.
          @param reprojectAxis By default the method returns the 'intuitive' result
              that is, if you projected the local Y of the quaternion onto the X and
              Y axes, the angle between them is returned. If set tok_false though, the
              result is the actual yaw that will be used to implement the quaternion,
              which is the shortest possible path to get to the same orientation and
              may involve less axial rotation.
          */
        /// 计算并返回当前旋转的滚转角。
        Radian getRoll(bool reproject_axis = true) const;
        /** Calculate the local pitch element of this quaternion
        @param reprojectAxis By default the method returns the 'intuitive' result
            that is, if you projected the local Z of the quaternion onto the X and
            Y axes, the angle between them is returned. If set tok_true though, the
            result is the actual yaw that will be used to implement the quaternion,
            which is the shortest possible path to get to the same orientation and
            may involve less axial rotation.
        */
        /// 计算并返回当前旋转的俯仰角。
        Radian getPitch(bool reproject_axis = true) const;
        /** Calculate the local yaw element of this quaternion
        @param reprojectAxis By default the method returns the 'intuitive' result
            that is, if you projected the local Z of the quaternion onto the X and
            Z axes, the angle between them is returned. If set tok_true though, the
            result is the actual yaw that will be used to implement the quaternion,
            which is the shortest possible path to get to the same orientation and
            may involve less axial rotation.
        */
        /// 计算并返回当前旋转的偏航角。
        Radian getYaw(bool reproject_axis = true) const;

        /** Performs Spherical linear interpolation between two quaternions, and returns the result.
            sLerp ( 0.0f, A, B ) = A
            sLerp ( 1.0f, A, B ) = B
            @returns Interpolated quaternion
            @remarks
            sLerp has the proprieties of performing the interpolation at constant
            velocity, and being torque-minimal (unless shortestPath=false).
            However, it's NOT commutative, which means
            Slerp ( 0.75f, A, B ) != Slerp ( 0.25f, B, A );
            therefore be careful if your code relies in the order of the operands.
            This is specially important in IK animation.
        */
        /// 沿四元数球面按给定比例插值，并可选择最短旋转路径。
        static Quaternion sLerp(float t, const Quaternion& kp, const Quaternion& kq, bool shortest_path = false);

        /** Performs Normalised linear interpolation between two quaternions, and returns the result.
                nLerp ( 0.0f, A, B ) = A
                nLerp ( 1.0f, A, B ) = B
                @remarks
                nLerp is faster than sLerp.
                Nlerp has the proprieties of being commutative (@See Slerp;
                commutativity is desired in certain places, like IK animation), and
                being torque-minimal (unless shortestPath=false). However, it's performing
                the interpolation at non-constant velocity; sometimes this is desired,
                sometimes it is not. Having a non-constant velocity can produce a more
                natural rotation feeling without the need of tweaking the weights; however
                if your scene relies on the timing of the rotation or assumes it will point
                at a specific angle at a specific weight value, sLerp is a better choice.
            */
        /// 对四元数做归一化线性插值，并可选择最短旋转路径。
        static Quaternion nLerp(float t, const Quaternion& kp, const Quaternion& kq, bool shortest_path = false);

        /// 计算并返回当前四元数的共轭。
        Quaternion conjugate() const { return Quaternion(w, -x, -y, -z); }

        // special values
        /// 定义所有分量为零的常量。
        static const Quaternion ZERO;
        /// 定义单位值常量。
        static const Quaternion IDENTITY;

        /// 定义四元数插值判断近似重合时使用的容差。
        static const float k_epsilon;
    };
} // namespace Piccolo
