#pragma once

#ifndef POLYAM_AMSURFACESLICER_H
#define POLYAM_AMSURFACESLICER_H

#include "AMSlicer.h"
#include "AMLayerSlicer.h"
#include "AMParameter.h"
#include "AMEntity.h"

namespace polyam {

class AMSurfaceSlicer : public AMLayerSlicer { 
public:

    AMSurfaceSlicer(AMEntity* entity);
    virtual ~AMSurfaceSlicer()=default;

    virtual void show(bool isShow,int index=-1) override;
    virtual void draw() override;

    virtual void run() override;
   
    virtual ALGO_TYPE getType() const override {return ALGO_TYPE::SURFACE_SLICER;};
private:
};

}

#endif