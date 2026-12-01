#pragma once

#include "runtime/core/math/random.h"

#include <algorithm>
#include <cmath>
#include <limits>

#define CMP(x, y) (fabsf(x - y) < FLT_EPSILON * fmaxf(1.0f, fmaxf(fabsf(x), fabsf(y))))

namespace Piccolo
{
    static const float Math_POS_INFINITY = std::numeric_limits<float>::infinity();
    static const float Math_NEG_INFINITY = -std::numeric_limits<float>::infinity();
    static const float Math_PI           = 3.14159265358979323846264338327950288f;
    static const float Math_ONE_OVER_PI  = 1.0f / Math_PI;
    static const float Math_TWO_PI       = 2.0f * Math_PI;
    static const float Math_HALF_PI      = 0.5f * Math_PI;
    static const float Math_fDeg2Rad     = Math_PI / 180.0f;
    static const float Math_fRad2Deg     = 180.0f / Math_PI;
    static const float Math_LOG2         = log(2.0f);
    static const float Math_EPSILON      = 1e-6f;

    static const float Float_EPSILON  = FLT_EPSILON;
    static const float Double_EPSILON = DBL_EPSILON;

    /// 以弧度保存角度，并提供角度制转换和算术运算。
    class Radian;
    /// 按照 Math 当前使用的角度单位保存角度。
    class Angle;
    /// 以角度制保存角度，并提供弧度转换和算术运算。
    class Degree;

    /// 表示二维向量，并提供常用的向量运算。
    class Vector2;
    /// 表示三维向量，并提供长度、方向和几何运算。
    class Vector3;
    /// 表示四维向量或齐次坐标。
    class Vector4;
    /// 表示三阶矩阵，主要用于三维旋转与线性变换。
    class Matrix3x3;
    /// 表示四阶矩阵，用于组合三维平移、旋转、缩放和投影。
    class Matrix4x4;
    /// 表示三维旋转四元数，并提供旋转插值和转换操作。
    class Quaternion;

    /// 以弧度保存角度，并提供角度制转换和算术运算。
    class Radian
    {
        /// 保存当前对象使用的弧度值。
        float m_rad;

    public:
        /// 构造 Radian 实例所需的状态。
        explicit Radian(float r = 0) : m_rad(r) {}
        /// 构造 Radian 实例所需的状态。
        explicit Radian(const Degree& d);
        /// 执行该类型定义的运算，并返回运算结果。
        Radian& operator=(float f)
        {
            m_rad = f;
            return *this;
        }
        /// 执行该类型定义的运算，并返回运算结果。
        Radian& operator=(const Degree& d);

        /// 返回弧度值。
        float valueRadians() const { return m_rad; }
        /// 返回角度值。
        float valueDegrees() const; // see bottom of this file
        /// 返回角度单位值。
        float valueAngleUnits() const;

        /// 设置数值。
        void setValue(float f) { m_rad = f; }

        /// 执行该类型定义的运算，并返回运算结果。
        const Radian& operator+() const { return *this; }
        /// 执行该类型定义的运算，并返回运算结果。
        Radian        operator+(const Radian& r) const { return Radian(m_rad + r.m_rad); }
        /// 执行该类型定义的运算，并返回运算结果。
        Radian        operator+(const Degree& d) const;
        /// 执行该类型定义的运算，并返回运算结果。
        Radian&       operator+=(const Radian& r)
        {
            m_rad += r.m_rad;
            return *this;
        }
        /// 执行该类型定义的运算，并返回运算结果。
        Radian& operator+=(const Degree& d);
        /// 执行该类型定义的运算，并返回运算结果。
        Radian  operator-() const { return Radian(-m_rad); }
        /// 执行该类型定义的运算，并返回运算结果。
        Radian  operator-(const Radian& r) const { return Radian(m_rad - r.m_rad); }
        /// 执行该类型定义的运算，并返回运算结果。
        Radian  operator-(const Degree& d) const;
        /// 执行该类型定义的运算，并返回运算结果。
        Radian& operator-=(const Radian& r)
        {
            m_rad -= r.m_rad;
            return *this;
        }
        /// 执行该类型定义的运算，并返回运算结果。
        Radian& operator-=(const Degree& d);
        /// 执行该类型定义的运算，并返回运算结果。
        Radian  operator*(float f) const { return Radian(m_rad * f); }
        /// 执行该类型定义的运算，并返回运算结果。
        Radian  operator*(const Radian& f) const { return Radian(m_rad * f.m_rad); }
        /// 执行该类型定义的运算，并返回运算结果。
        Radian& operator*=(float f)
        {
            m_rad *= f;
            return *this;
        }
        /// 执行该类型定义的运算，并返回运算结果。
        Radian  operator/(float f) const { return Radian(m_rad / f); }
        /// 执行该类型定义的运算，并返回运算结果。
        Radian& operator/=(float f)
        {
            m_rad /= f;
            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        bool operator<(const Radian& r) const { return m_rad < r.m_rad; }
        /// 执行该类型定义的运算，并返回运算结果。
        bool operator<=(const Radian& r) const { return m_rad <= r.m_rad; }
        /// 执行该类型定义的运算，并返回运算结果。
        bool operator==(const Radian& r) const { return m_rad == r.m_rad; }
        /// 执行该类型定义的运算，并返回运算结果。
        bool operator!=(const Radian& r) const { return m_rad != r.m_rad; }
        /// 执行该类型定义的运算，并返回运算结果。
        bool operator>=(const Radian& r) const { return m_rad >= r.m_rad; }
        /// 执行该类型定义的运算，并返回运算结果。
        bool operator>(const Radian& r) const { return m_rad > r.m_rad; }
    };

    /** Wrapper class which indicates a given angle value is in Degrees.
    @remarks
        Degree values are interchangeable with Radian values, and conversions
        will be done automatically between them.
    */
    /// 以角度制保存角度，并提供弧度转换和算术运算。
    class Degree
    {
        float m_deg; // if you get an error here - make sure to define/typedef 'float' first

    public:
        /// 构造 Degree 实例所需的状态。
        explicit Degree(float d = 0) : m_deg(d) {}
        /// 构造 Degree 实例所需的状态。
        explicit Degree(const Radian& r) : m_deg(r.valueDegrees()) {}
        /// 执行该类型定义的运算，并返回运算结果。
        Degree& operator=(float f)
        {
            m_deg = f;
            return *this;
        }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree& operator=(const Degree& d) = default;
        /// 执行该类型定义的运算，并返回运算结果。
        Degree& operator=(const Radian& r)
        {
            m_deg = r.valueDegrees();
            return *this;
        }

        /// 返回角度值。
        float valueDegrees() const { return m_deg; }
        /// 返回弧度值。
        float valueRadians() const; // see bottom of this file
        /// 返回角度单位值。
        float valueAngleUnits() const;

        /// 执行该类型定义的运算，并返回运算结果。
        const Degree& operator+() const { return *this; }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree        operator+(const Degree& d) const { return Degree(m_deg + d.m_deg); }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree        operator+(const Radian& r) const { return Degree(m_deg + r.valueDegrees()); }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree&       operator+=(const Degree& d)
        {
            m_deg += d.m_deg;
            return *this;
        }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree& operator+=(const Radian& r)
        {
            m_deg += r.valueDegrees();
            return *this;
        }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree  operator-() const { return Degree(-m_deg); }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree  operator-(const Degree& d) const { return Degree(m_deg - d.m_deg); }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree  operator-(const Radian& r) const { return Degree(m_deg - r.valueDegrees()); }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree& operator-=(const Degree& d)
        {
            m_deg -= d.m_deg;
            return *this;
        }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree& operator-=(const Radian& r)
        {
            m_deg -= r.valueDegrees();
            return *this;
        }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree  operator*(float f) const { return Degree(m_deg * f); }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree  operator*(const Degree& f) const { return Degree(m_deg * f.m_deg); }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree& operator*=(float f)
        {
            m_deg *= f;
            return *this;
        }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree  operator/(float f) const { return Degree(m_deg / f); }
        /// 执行该类型定义的运算，并返回运算结果。
        Degree& operator/=(float f)
        {
            m_deg /= f;
            return *this;
        }

        /// 执行该类型定义的运算，并返回运算结果。
        bool operator<(const Degree& d) const { return m_deg < d.m_deg; }
        /// 执行该类型定义的运算，并返回运算结果。
        bool operator<=(const Degree& d) const { return m_deg <= d.m_deg; }
        /// 执行该类型定义的运算，并返回运算结果。
        bool operator==(const Degree& d) const { return m_deg == d.m_deg; }
        /// 执行该类型定义的运算，并返回运算结果。
        bool operator!=(const Degree& d) const { return m_deg != d.m_deg; }
        /// 执行该类型定义的运算，并返回运算结果。
        bool operator>=(const Degree& d) const { return m_deg >= d.m_deg; }
        /// 执行该类型定义的运算，并返回运算结果。
        bool operator>(const Degree& d) const { return m_deg > d.m_deg; }
    };

    /** Wrapper class which identifies a value as the currently default angle
        type, as defined by Math::setAngleUnit.
    @remarks
        Angle values will be automatically converted between radians and degrees,
        as appropriate.
    */
    /// 按照 Math 当前使用的角度单位保存角度。
    class Angle
    {
        /// 保存当前对象使用的角度。
        float m_angle;

    public:
        /// 构造 Angle 实例所需的状态。
        explicit Angle(float angle) : m_angle(angle) {}
        /// 构造 Angle 实例所需的状态。
        Angle() { m_angle = 0; }

        /// 执行该类型定义的运算，并返回运算结果。
        explicit operator Radian() const;
        /// 执行该类型定义的运算，并返回运算结果。
        explicit operator Degree() const;
    };

    /// 提供标量数学函数、角度转换和投影矩阵构造方法。
    class Math
    {
    private:
        /// 列出角度单位值可使用的离散取值。
        enum class AngleUnit
        {
            AU_DEGREE,
            AU_RADIAN
        };

        // angle units used by the api
        /// 保存当前对象使用的角度单位值。
        static AngleUnit k_AngleUnit;

    public:
        /// 构造 Math 实例所需的状态。
        Math();

        /// 返回输入值的绝对值。
        static float abs(float value) { return std::fabs(value); }
        /// 检查nan 数据。
        static bool  isNan(float f) { return std::isnan(f); }
        /// 返回输入值的平方。
        static float sqr(float value) { return value * value; }
        /// 计算并返回输入值的平方根。
        static float sqrt(float fValue) { return std::sqrt(fValue); }
        /// 计算并返回输入值平方根的倒数。
        static float invSqrt(float value) { return 1.f / sqrt(value); }
        /// 按给定容差比较两个浮点数是否近似相等。
        static bool  realEqual(float a, float b, float tolerance = std::numeric_limits<float>::epsilon());
        /// 把输入值限制在给定的最小值和最大值之间。
        static float clamp(float v, float min, float max) { return std::clamp(v, min, max); }
        /// 返回各分量中的最大值。
        static float getMaxElement(float x, float y, float z) { return std::max({x, y, z}); }

        /// 把角度制数值转换为弧度。
        static float degreesToRadians(float degrees);
        /// 把弧度数值转换为角度制。
        static float radiansToDegrees(float radians);
        /// 把当前角度单位转换为弧度。
        static float angleUnitsToRadians(float units);
        /// 把弧度转换为当前角度单位。
        static float radiansToAngleUnits(float radians);
        /// 把当前角度单位转换为角度制。
        static float angleUnitsToDegrees(float units);
        /// 把角度制转换为当前角度单位。
        static float degreesToAngleUnits(float degrees);

        /// 计算并返回输入角度的正弦值。
        static float  sin(const Radian& rad) { return std::sin(rad.valueRadians()); }
        /// 计算并返回输入角度的正弦值。
        static float  sin(float value) { return std::sin(value); }
        /// 计算并返回输入角度的余弦值。
        static float  cos(const Radian& rad) { return std::cos(rad.valueRadians()); }
        /// 计算并返回输入角度的余弦值。
        static float  cos(float value) { return std::cos(value); }
        /// 计算并返回输入角度的正切值。
        static float  tan(const Radian& rad) { return std::tan(rad.valueRadians()); }
        /// 计算并返回输入角度的正切值。
        static float  tan(float value) { return std::tan(value); }
        /// 计算并返回反余弦角度，并限制输入避免浮点越界。
        static Radian acos(float value);
        /// 计算并返回反正弦角度，并限制输入避免浮点越界。
        static Radian asin(float value);
        /// 计算并返回输入值的反正切角度。
        static Radian atan(float value) { return Radian(std::atan(value)); }
        /// 根据 Y、X 分量计算完整象限范围内的反正切角度。
        static Radian atan2(float y_v, float x_v) { return Radian(std::atan2(y_v, x_v)); }

        template<class T>
        /// 返回两个输入值中的较大值。
        static constexpr T max(const T A, const T B)
        {
            return std::max(A, B);
        }

        template<class T>
        /// 返回两个输入值中的较小值。
        static constexpr T min(const T A, const T B)
        {
            return std::min(A, B);
        }

        template<class T>
        /// 返回三个输入值中的最大值。
        static constexpr T max3(const T A, const T B, const T C)
        {
            return std::max({A, B, C});
        }

        template<class T>
        /// 执行 min3 对应的处理流程。
        static constexpr T min3(const T A, const T B, const T C)
        {
            return std::min({A, B, C});
        }

        static Matrix4x4
        /// 生成view_matrix 数据。
        makeViewMatrix(const Vector3& position, const Quaternion& orientation, const Matrix4x4* reflect_matrix = nullptr);

        static Matrix4x4
        /// 生成look_at_matrix 数据。
        makeLookAtMatrix(const Vector3& eye_position, const Vector3& target_position, const Vector3& up_dir);

        /// 生成perspective_matrix 数据。
        static Matrix4x4 makePerspectiveMatrix(Radian fovy, float aspect, float znear, float zfar);

        static Matrix4x4
        /// 生成投影。
        makeOrthographicProjectionMatrix(float left, float right, float bottom, float top, float znear, float zfar);
        
        static Matrix4x4
        /// 生成投影。
        makeOrthographicProjectionMatrix01(float left, float right, float bottom, float top, float znear, float zfar);
    };

    // these functions could not be defined within the class definition of class
    // Radian because they required class Degree to be defined
    /// 构造 Radian 实例所需的状态。
    inline Radian::Radian(const Degree& d) : m_rad(d.valueRadians()) {}
    /// 执行该类型定义的运算，并返回运算结果。
    inline Radian& Radian::operator=(const Degree& d)
    {
        m_rad = d.valueRadians();
        return *this;
    }
    /// 执行该类型定义的运算，并返回运算结果。
    inline Radian Radian::operator+(const Degree& d) const { return Radian(m_rad + d.valueRadians()); }
    /// 执行该类型定义的运算，并返回运算结果。
    inline Radian& Radian::operator+=(const Degree& d)
    {
        m_rad += d.valueRadians();
        return *this;
    }
    /// 执行该类型定义的运算，并返回运算结果。
    inline Radian Radian::operator-(const Degree& d) const { return Radian(m_rad - d.valueRadians()); }
    /// 执行该类型定义的运算，并返回运算结果。
    inline Radian& Radian::operator-=(const Degree& d)
    {
        m_rad -= d.valueRadians();
        return *this;
    }

    /// 返回角度值。
    inline float Radian::valueDegrees() const { return Math::radiansToDegrees(m_rad); }

    /// 返回角度单位值。
    inline float Radian::valueAngleUnits() const { return Math::radiansToAngleUnits(m_rad); }

    /// 返回弧度值。
    inline float Degree::valueRadians() const { return Math::degreesToRadians(m_deg); }

    /// 返回角度单位值。
    inline float Degree::valueAngleUnits() const { return Math::degreesToAngleUnits(m_deg); }

    /// 执行该类型定义的运算，并返回运算结果。
    inline Angle::operator Radian() const { return Radian(Math::angleUnitsToRadians(m_angle)); }

    /// 执行该类型定义的运算，并返回运算结果。
    inline Angle::operator Degree() const { return Degree(Math::angleUnitsToDegrees(m_angle)); }

    /// 执行该类型定义的运算，并返回运算结果。
    inline Radian operator*(float a, const Radian& b) { return Radian(a * b.valueRadians()); }

    /// 执行该类型定义的运算，并返回运算结果。
    inline Radian operator/(float a, const Radian& b) { return Radian(a / b.valueRadians()); }

    /// 执行该类型定义的运算，并返回运算结果。
    inline Degree operator*(float a, const Degree& b) { return Degree(a * b.valueDegrees()); }

    /// 执行该类型定义的运算，并返回运算结果。
    inline Degree operator/(float a, const Degree& b) { return Degree(a / b.valueDegrees()); }
} // namespace Piccolo
