#pragma once

#ifndef POLYGUI_AMLAYERGUI_H
#define POLYGUI_AMLAYERGUI_H

#include "PolyAM/AMLayer.h"
#include "AMEntityGui.h"
#include "PolyGUI/poly_gui.h"


namespace polygui{

    class AMLayerGui : public AMEntityGui { 
    public:
        AMLayerGui(std::string name,polyam::AMEntity* entity);
        ~AMLayerGui()=default;

        virtual void draw() override;
        virtual void show(bool is_show) override;

       
    protected:
       
       
    };
}


#endif
