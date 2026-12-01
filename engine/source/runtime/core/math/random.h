#pragma once

#include <algorithm>
#include <cfloat>
#include <random>

namespace Piccolo
{
    template<typename NumericType>
    using uniform_distribution = typename std::conditional<std::is_integral<NumericType>::value,
                                                           std::uniform_int_distribution<NumericType>,
                                                           std::uniform_real_distribution<NumericType>>::type;

    template<typename RandomEngine = std::default_random_engine>
    /// 封装标准随机数引擎，并提供常用概率分布。
    class RandomNumberGenerator
    {

    private:
        /// 保存当前对象使用的随机数引擎。
        RandomEngine m_engine;

    public:
        template<typename... Params>
        /// 构造 RandomNumberGenerator 实例所需的状态。
        explicit RandomNumberGenerator(Params&&... params) : m_engine(std::forward<Params>(params)...)
        {}

        template<typename... Params>
        /// 设置随机数引擎的种子。
        void seed(Params&&... seeding)
        {
            m_engine.seed(std::forward<Params>(seeding)...);
        }

        template<typename DistributionFunc, typename... Params>
        /// 使用当前随机数引擎和分布生成一个样本。
        typename DistributionFunc::result_type distribution(Params&&... params)
        {
            DistributionFunc dist(std::forward<Params>(params)...);
            return dist(m_engine);
        }

        template<typename NumericType>
        /// 生成指定闭区间内的均匀分布随机数。
        NumericType uniformDistribution(NumericType lower, NumericType upper)
        {
            if (lower == upper)
            {
                return lower;
            }
            return distribution<uniform_distribution<NumericType>>(lower, upper);
        }

        /// 生成零到一之间的均匀随机数。
        float uniformUnit() { return uniformDistribution(0.f, std::nextafter(1.f, FLT_MAX)); }

        /// 生成负一到一之间的均匀随机数。
        float uniformSymmetry() { return uniformDistribution(-1.f, std::nextafter(1.f, FLT_MAX)); }

        /// 按给定成功概率生成布尔随机值。
        bool bernoulliDistribution(float probability) { return distribution<std::bernoulli_distribution>(probability); }

        /// 按给定均值和标准差生成正态分布随机数。
        float normalDistribution(float mean, float stddev)
        {
            return distribution<std::normal_distribution<float>>(mean, stddev);
        }

        template<typename DistributionFunc, typename Range, typename... Params>
        /// 返回当前随机数生成器。
        void generator(Range&& range, Params&&... params)
        {
            // using ResultType = typename DistributionFunc::result_type;

            DistributionFunc dist(std::forward<Params>(params)...);
            return std::generate(std::begin(range), std::end(range), [&] { return dist(m_engine); });
        }
    };

    template<typename DistributionFunc,
             typename RandomEngine = std::default_random_engine,
             typename SeedType     = std::seed_seq>
    /// 把指定概率分布绑定到随机数引擎，生成对应类型的样本。
    class DistRandomNumberGenerator
    {
        using ResultType = typename DistributionFunc::result_type;

    private:
        /// 保存当前对象使用的随机数引擎。
        RandomEngine      m_engine;
        /// 引用当前流程使用的nullptr 数据。
        DistributionFunc* m_dist = nullptr;

    public:
        template<typename... Params>
        /// 构造 DistRandomNumberGenerator 实例所需的状态。
        explicit DistRandomNumberGenerator(SeedType&& seeding, Params&&...  /*params*/) : m_engine(seeding)
        {
            // m_dist = CHAOS_NEW_T(DistributionFunc)(std::forward<Params>(params)...);
        }

        /// 释放 DistRandomNumberGenerator 实例所需的状态。
        ~DistRandomNumberGenerator() { CHAOS_DELETE_T(m_dist); }

        template<typename... Params>
        /// 设置随机数引擎的种子。
        void seed(Params&&... params)
        {
            m_engine.seed(std::forward<Params>(params)...);
        }

        /// 生成并返回下一个随机样本。
        ResultType next() { return (*m_dist)(m_engine); }
    };

    using DefaultRNG = RandomNumberGenerator<std::mt19937>;
} // namespace Chaos
