# pragma once

#ifndef POLYAM_AMSURFACEOFFSET_H
#define POLYAM_AMSURFACEOFFSET_H

#include "AMOffset.h"
#include "AMEntity.h"
#include "PolyAlgo/surface_offset.h"




namespace polyam {

    class AMSurfaceOffset : public AMOffset {
    public:
        AMSurfaceOffset(AMEntity* entity);
        virtual ~AMSurfaceOffset() = default;
        virtual void draw() override;
        virtual void show(bool isShow,int index=-1) override;
        virtual void run() override;
        virtual ALGO_TYPE getType() const override;

    private:
        //AMEntity* m_entity;
        //std::unique_ptr<polyalgo::SurfaceOffset> m_offset;
        
    };
}


#endif
