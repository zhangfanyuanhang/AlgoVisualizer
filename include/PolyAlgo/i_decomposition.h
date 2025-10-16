#pragma once
#ifndef POLYALGO_I_DECOMPOSITION_H
#define POLYALGO_I_DECOMPOSITION_H


#include <memory>
#include <string>
#include "algo_param.h"
#include "algo_data.h"


namespace polyalgo {

    /**
     * @brief IOffset 接口类，用于定义切片器的基本行为
     */
    class IDecomposition  {
    protected:
        IDecomposition() = default;
    public:
        virtual ~IDecomposition() = default;

        /**
         * @brief 执行操作
         * @param param 参数
         * @param data 数据
         */
        virtual void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) = 0;
        /**
         * @brief 设置算法持续数据
         * @param persistent 持续数据指针
         */
        virtual void setData(const void*)  = 0;
    };

} // namespace polyalgo


#endif // POLYALGO_I_DECOMPOSITION_H