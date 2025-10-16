#pragma once

#ifndef POLYAM_AMSLICER_H
#define POLYAM_AMSLICER_H

#include <vector>
#include <memory>
#include "AMRegion.h"
#include "AMUtils.h"
#include "PolyCore/poly_mesh.h"
#include "PolyCore/poly_vector.h"
#include "AMParameter.h"
#include "PolyAlgo/slicer.h"
#include "AMEntity.h"
#include "AMTree.h"
#include "AMAlgo.h"


namespace polyam {
  
    class AMSlicer:public AMAlgo {
    public:
       
        AMSlicer(AMEntity* entity):AMAlgo(),m_entity(entity){};
       virtual  ~AMSlicer() = default;

        virtual void run() = 0;
        
        virtual inline const std::string& getName()const {return m_entity->getName();};
        virtual void draw() = 0;
        virtual void show(bool isShow,int index=-1) = 0;
       virtual ALGO_TYPE getType() const = 0;
    protected:
        std::unique_ptr<polyalgo::Slicer> m_slicer;
        AMEntity* m_entity;

        

    };
}  // namespace polycore

#endif // AM_OBJECT_H