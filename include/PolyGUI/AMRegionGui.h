#pragma once

#ifndef POLYGUI_AMREGIONGUI_H
#define POLYGUI_AMREGIONGUI_H

#include "PolyAM/AMRegion.h"
#include "AMEntityGui.h"
#include "PolyGUI/poly_gui.h"


namespace polygui{

    class AMRegionGui : public AMEntityGui { 
    public:
        AMRegionGui(std::string name,polyam::AMEntity* entity);
        ~AMRegionGui()=default;

        virtual void draw() override;
        virtual void show(bool is_show) override;

       

    protected:
      
       
       
    };
}


#endif
