
#pragma  once

#ifndef SKELETON_PARAM_H
#define SKELETON_PARAM_H   

#include <memory>
#include <string>
#include "algo_param.h"


namespace polyalgo {

    /**
     * @brief SliceParam 类用于存储切片参数
     */
    class SkeletonParam :public AlgoParam {
        public:
        SkeletonParam() = default;
        virtual ~SkeletonParam() = default;

    };
    class Skeleton2DParam : public SkeletonParam
    {
      
        public:
        Skeleton2DParam() = default;    
        ~Skeleton2DParam() = default;

        float m_prune_factor = 1.0f;
    };
} // namespace polyalgo

#endif