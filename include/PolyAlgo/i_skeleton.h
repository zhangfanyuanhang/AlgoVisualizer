# pragma once

#ifndef POLYALGO_ISKELETON_H
#define POLYALGO_ISKELETON_H

#include <memory>

#include "algo_param.h"
#include "algo_data.h"

namespace polyalgo {


    class ISkeleton { 
         protected:
        ISkeleton() = default;
    public:
        virtual ~ISkeleton() = default;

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

}


#endif // POLYALGO_ISKELETON_H