#pragma once

#ifndef POLYGUI_AM_SURFACE_OFFSET_GUI_H
#define POLYGUI_AM_SURFACE_OFFSET_GUI_H

#include "polygui/algo_gui.h"

namespace polygui
{ 
    class AMSurfaceOffsetGui:public AlgoGui
    { 
        public:
        AMSurfaceOffsetGui(const std::string& name,polyam::AMEntity* entity);
        virtual ~AMSurfaceOffsetGui()=default;

        virtual void draw() override;
        virtual void show(bool is_show) override;

    public:
      

    };

}


#endif
