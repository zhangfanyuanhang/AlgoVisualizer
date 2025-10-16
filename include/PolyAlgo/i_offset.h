#pragma once
#ifndef POLYALGO_I_OFFSET_H
#define POLYALGO_I_OFFSET_H


#include <memory>
#include <string>
#include "algo_param.h"
#include "algo_data.h"


namespace polyalgo {

    /**
     * @brief IOffset 接口类，用于定义切片器的基本行为
     */
    class IOffset  {
    protected:
        IOffset() = default;
    public:
        virtual ~IOffset() = default;

        /**
         * @brief 执行偏置操作
         * @param param 偏置参数
         * @param data 偏置数据
         */
        virtual void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) = 0;
        /**
         * @brief 设置算法持续数据
         * @param persistent 持续数据指针
         */
        virtual void setData(const void*)  = 0;
    };

} // namespace polyalgo


#endif // POLYALGO_I_OFFSET_H