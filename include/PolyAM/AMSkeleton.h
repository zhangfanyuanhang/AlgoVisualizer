# pragma once

#ifndef POLYAM_AMSKELETON_H
#define POLYAM_AMSKELETON_H

#include "AMAlgo.h"
#include "AMEntity.h"
#include "PolyAlgo/skeleton.h"




namespace polyam {

    class AMSkeleton : public AMAlgo {
    protected:
        AMSkeleton(AMEntity* entity):AMAlgo(),m_entity(entity){}
    public:
        virtual ~AMSkeleton() = default;
        virtual void draw() =0;
        virtual void show(bool isShow,int index=-1) =0;
        virtual void run() =0;
        virtual ALGO_TYPE getType() const =0;

    protected:
        AMEntity* m_entity;
        std::unique_ptr<polyalgo::Skeleton> m_skeleton;
        
    };
}


#endif
