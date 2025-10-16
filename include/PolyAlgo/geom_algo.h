#pragma once
#ifndef POLYALGO_GEOMALGO_H
#define POLYALGO_GEOMALGO_H

#include "i_geom_algo.h"

namespace polyalgo {

    // 基类 AlgorithmBase
    class GeomAlgo :public virtual IGeomAlgo {
   protected:
        GeomAlgo(const void * persistent) : IGeomAlgo(),m_geom(const_cast<void*>(persistent)) {}

    public:
        virtual ~GeomAlgo() = default;


        virtual void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) = 0;
        virtual void setData(const void*)  = 0;

    protected:

        void* m_geom = nullptr;
    };

}

#endif