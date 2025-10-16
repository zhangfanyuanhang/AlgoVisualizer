# pragma once

#ifndef POLYAM_AMDECOMPOSITION_H
#define POLYAM_AMDECOMPOSITION_H

#include "AMAlgo.h"
#include "AMEntity.h"
#include "PolyAlgo/decomposition.h"




namespace polyam {

    class AMDecomposition : public AMAlgo {
    protected:
        AMDecomposition(AMEntity* entity):AMAlgo(),m_entity(entity){}
    public:
        virtual ~AMDecomposition() = default;
        virtual void draw() =0;
        virtual void show(bool isShow,int index=-1) =0;
        virtual void run() =0;
        virtual ALGO_TYPE getType() const =0;

    protected:
        AMEntity* m_entity;
        std::unique_ptr<polyalgo::Decomposition> m_decomposition;
        
    };
}


#endif
