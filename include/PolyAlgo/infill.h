#pragma once
#ifndef POLYALGO_OFFSET_H
#define POLYALGO_OFFSET_H 

#include "algo_param.h"
#include "algo_data.h" 
#include "geom_algo.h"
#include "i_infill.h"



namespace polyalgo{

    class Infill:public GeomAlgo , public IInfill{
        protected:
        Infill(const void * persistent) : GeomAlgo(persistent), IInfill(){}
    public:
        Infill() = default;
        virtual ~Infill() = default;

        virtual void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) = 0;
        virtual void setData(const void*)  = 0;
       
    };
}

#endif // POLYALGO_OFFSET_H