# pragma once

#ifndef POLYALGO_DECOMPOSITION_PARAM_H
#define POLYALGO_DECOMPOSITION_PARAM_H 

#include "algo_param.h"

namespace polyalgo{
     /**
     * @brief SliceParam 类用于存储切片参数
     */
    class DecompositionParam :public AlgoParam {
        public:
        DecompositionParam() = default;
        virtual ~DecompositionParam() = default;

    };
    class Decomposition2DParam : public DecompositionParam
    {
      
        public:
        Decomposition2DParam() = default;    
        ~Decomposition2DParam() = default;

        float m_decomp_factor = 1.0f;
    };
}

#endif