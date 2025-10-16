#pragma once

#ifndef POLYALGO_OFFSET_PARAM_H
#define POLYALGO_OFFSET_PARAM_H

#include "PolyAlgo/algo_param.h"

namespace polyalgo {

    
    class OffsetParam:public AlgoParam
    {
    public:
        OffsetParam() = default;
        virtual ~OffsetParam() = default;
        
    };

    class SurfaceOffsetParam : public OffsetParam
    {
    public:
        SurfaceOffsetParam(float offset): m_offset(offset) {};
        virtual ~SurfaceOffsetParam() = default;

        float m_offset = 0.0f;
        // 体素大小
        float m_voxel_size = 1.0f;
        // 带宽
        float m_band_width = 3.0f;
    };

}
#endif // POLYALGO_OFFSET_PARAM_H