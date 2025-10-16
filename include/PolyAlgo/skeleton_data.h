
#pragma once

#ifndef SKELETON_DATA_H
#define SKELETON_DATA_H        

#include <vector>
#include <tuple>
#include <memory>
#include "PolyCore/poly_vector.h"
#include "PolyCore/poly_line.h"
#include "PolyAlgo/algo_data.h"
#include "PolyCore/poly_plane.h"

namespace polyalgo {

    /**
     * @brief SliceData 类用于存储切片数据
     */
    class SkeletonData :public AlgoData {      
    public:
        SkeletonData() = default;
       virtual  ~SkeletonData() = default;

       virtual void getData(std::vector<std::unique_ptr<polycore::Polyline>>& polylines)=0;
        
    };

    class Skeleton2DData : public SkeletonData
    {
    public:
        Skeleton2DData() = default;
        ~Skeleton2DData() = default;

        void getData(std::vector<std::unique_ptr<polycore::Polyline>>& polylines) override;
     
        std::vector<std::vector<int>> branches;
        std::vector<polycore::Vector2d> vertices;
        polycore::PolyPlane plane;
    };

} // namespace polyalgo

#endif // SKELETON_DATA_H