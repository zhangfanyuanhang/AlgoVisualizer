# pragma once

#ifndef POLYAM_AMOFFSET_H
#define POLYAM_AMOFFSET_H

#include "AMAlgo.h"
#include "AMEntity.h"
#include "PolyAlgo/offset.h"




namespace polyam {

    class AMOffset : public AMAlgo {
    protected:
        AMOffset(AMEntity* entity):AMAlgo(),m_entity(entity){}
    public:
        virtual ~AMOffset() = default;
        virtual void draw() =0;
        virtual void show(bool isShow,int index=-1) =0;
        virtual void run() =0;
        virtual ALGO_TYPE getType() const =0;

    protected:
        AMEntity* m_entity;
        std::unique_ptr<polyalgo::Offset> m_offset;
        
    };
}


#endif
