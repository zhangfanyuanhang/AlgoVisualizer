#pragma once

#ifndef POLYAM_AMPLANESLICER_H
#define POLYAM_AMPLANESLICER_H

#include "AMSlicer.h"
#include "AMLayerSlicer.h"
#include "AMParameter.h"
#include "AMEntity.h"
#include "AMTree.h"
#include "AMVolume.h"
#include "PolyCore/tri_mesh.h"
#include "PolyAlgo/plane_slicer.h"




namespace polyam {

class AMPlaneSlicer : public AMLayerSlicer {
public:
    // AMPlaneSlicer(AMEntity* entity) : AMLayerSlicer(entity) {
    //     auto mesh = dynamic_cast<AMMesh*>(m_entity);
    //     auto tri_mesh = dynamic_cast<TriMesh*>(mesh->getMesh());
    //     m_slicer = std::make_unique<polyalgo::PlaneSlicer>(tri_mesh);
    // }
    AMPlaneSlicer(AMEntity* entity);
    virtual ~AMPlaneSlicer()=default;

    virtual void show(bool isShow,int index=-1) override;
    virtual void draw() override;

    virtual void run() override;
   
       virtual ALGO_TYPE getType() const override {return ALGO_TYPE::PLANE_SLICER;};
private:

};

}
#endif