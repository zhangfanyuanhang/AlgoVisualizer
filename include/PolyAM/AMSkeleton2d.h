# pragma once

#ifndef POLYAM_AMSKELETON2D_H
#define POLYAM_AMSKELETON2D_H

#include "AMSkeleton.h"
#include "AMEntity.h"
#include "PolyAlgo/skeleton2d.h"




namespace polyam {

    class AMSkeleton2D : public AMSkeleton {
    public:
        AMSkeleton2D(AMEntity* entity);
        virtual ~AMSkeleton2D() = default;
        virtual void draw() override;
        virtual void show(bool isShow,int index=-1) override;
        virtual void run() override;
        virtual ALGO_TYPE getType() const override;

    private:
        
        
    };
}


#endif
