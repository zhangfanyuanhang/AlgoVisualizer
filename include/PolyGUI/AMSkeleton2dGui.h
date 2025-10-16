#pragma once

#ifndef POLYGUI_AM_SKELETON2D_GUI_H
#define POLYGUI_AM_SKELETON2D_GUI_H

#include "polygui/algo_gui.h"

namespace polygui
{ 
    class AMSkeleton2DGui:public AlgoGui
    { 
        public:
        AMSkeleton2DGui(const std::string& name,polyam::AMEntity* entity);
        virtual ~AMSkeleton2DGui()=default;

        virtual void draw() override;
        virtual void show(bool is_show) override;

    public:
      

    };

}


#endif
