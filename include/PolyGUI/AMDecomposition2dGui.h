#pragma once

#ifndef POLYGUI_AM_DECOMPOSITION2D_GUI_H
#define POLYGUI_AM_DECOMPOSITION2D_GUI_H

#include "polygui/algo_gui.h"

namespace polygui
{ 
    class AMDecomposition2DGui:public AlgoGui
    { 
        public:
        AMDecomposition2DGui(const std::string& name,polyam::AMEntity* entity);
        virtual ~AMDecomposition2DGui()=default;

        virtual void draw() override;
        virtual void show(bool is_show) override;

    public:
      

    };

}


#endif
