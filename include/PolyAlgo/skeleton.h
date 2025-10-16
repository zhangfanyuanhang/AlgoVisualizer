# pragma once

#ifndef POLYALGO_SKELETON_H
#define POLYALGO_SKELETON_H

#include "geom_algo.h"
#include "i_skeleton.h"


namespace polyalgo {

// 骨架算法类
class Skeleton : public GeomAlgo , public virtual ISkeleton {

     protected:
        Skeleton(const void * persistent) : GeomAlgo(persistent), ISkeleton(){}
    public:
        Skeleton() = default;
        virtual ~Skeleton() = default;

        virtual void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) = 0;
        virtual void setData(const void*)  = 0;

};

}

#endif // POLYALGO_SKELETON_H