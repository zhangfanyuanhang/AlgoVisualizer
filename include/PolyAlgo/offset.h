#pragma once
#ifndef POLYALGO_OFFSET_H
#define POLYALGO_OFFSET_H 

#include "algo_param.h"
#include "algo_data.h" 
#include "geom_algo.h"
#include "i_offset.h"
#include "offset_param.h"




namespace polyalgo{

    class Offset:public GeomAlgo , public virtual IOffset{
        protected:
        Offset(const void * persistent) : GeomAlgo(persistent), IOffset(){}
    public:
        Offset() = default;
        virtual ~Offset() = default;


        virtual void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) = 0;
        virtual void setData(const void*)  = 0;
       
    };
}

#endif // POLYALGO_OFFSET_H