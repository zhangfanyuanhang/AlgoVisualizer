#pragma once
#ifndef POLYALGO_DECOMPOSITION_H
#define POLYALGO_DECOMPOSITION_H 

#include "algo_param.h"
#include "algo_data.h" 
#include "geom_algo.h"
#include "i_decomposition.h"



namespace polyalgo{

    class Decomposition:public GeomAlgo , public virtual IDecomposition{
        protected:
        Decomposition(const void * persistent) : GeomAlgo(persistent), IDecomposition(){}
    public:
        Decomposition() = default;
        virtual ~Decomposition() = default;

        virtual void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) = 0;
        virtual void setData(const void*)  = 0;
       
    };
}

#endif // POLYALGO_OFFSET_H