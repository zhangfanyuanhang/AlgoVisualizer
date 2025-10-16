#pragma once

#ifndef POLYAM_AMLAYERSLICER_H
#define POLYAM_AMLAYERSLICER_H

#include "PolyCore/poly_plane.h"
#include "AMRegion.h"
#include "AMSlicer.h"

namespace polyam
{

    class AMLayerSlicer : public AMSlicer { 
        public:
        AMLayerSlicer(AMEntity* entity): AMSlicer(entity){};
         virtual ~AMLayerSlicer() = default;
        
        virtual void run() = 0 ;
       
        virtual void draw() override;
        virtual void show(bool isShow,int index=-1)override;
        virtual ALGO_TYPE getType() const = 0;
        protected:
   

};

}

#endif

