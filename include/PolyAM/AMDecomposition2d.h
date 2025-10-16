# pragma once

#ifndef POLYAM_AMDECOMPOSITION2D_H
#define POLYAM_AMDECOMPOSITION2D_H

#include "AMDecomposition.h"
#include "AMEntity.h"
#include "PolyAlgo/decomposition2d.h"




namespace polyam {

    class AMDecomposition2D : public AMDecomposition {
    public:
        AMDecomposition2D(AMEntity* entity);
        virtual ~AMDecomposition2D() = default;
        virtual void draw() override;
        virtual void show(bool isShow,int index=-1) override;
        virtual void run() override;
        virtual ALGO_TYPE getType() const override;

    private:
        
        
    };
}


#endif
