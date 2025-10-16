#pragma once

#ifndef SLICER_H
#define SLICER_H    

#include <memory>
#include "slice_param.h"
#include "slice_data.h"
#include "geom_algo.h"
#include "i_slicer.h"




namespace polyalgo{

    class Slicer:public GeomAlgo , public virtual ISlicer{
        protected:
        Slicer(const void * persistent) : GeomAlgo(persistent), ISlicer(){}
    public:
        Slicer() = default;
        virtual ~Slicer() = default;

        virtual void slice(const std::unique_ptr<SliceParam>& param,std::unique_ptr<SliceData>& slice_data) = 0;

        virtual void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) = 0;
        virtual void setData(const void*)  = 0;
       
    };
}
#endif;
