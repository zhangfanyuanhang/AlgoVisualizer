#pragma once

#ifndef POLYALGO_I_GEOM_ALGO_H
#define POLYALGO_I_GEOM_ALGO_H

#include <memory>
#include <string>
#include "algo_param.h"
#include "algo_data.h"



namespace polyalgo {

    /**
     * @brief IGeomAlgo 接口类，用于定义几何算法的基本行为
     */
    class IGeomAlgo {
    protected:
        IGeomAlgo() = default;
    public:
        virtual ~IGeomAlgo() = default;

        /**
         * @brief 执行几何算法
         * @param param 算法参数
         * @param data 算法数据
         */
        virtual void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) = 0;

        /**
         * @brief 设置算法持续数据
         * @param persistent 持续数据指针
         */
        virtual void setData(const void*)  = 0;
    };

} // namespace polyalgo



#endif // POLYALGO_I_GEOM_ALGO_H