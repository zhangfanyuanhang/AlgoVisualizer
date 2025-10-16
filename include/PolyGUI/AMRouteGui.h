#pragma once

#ifndef POLYGUI_AMROUTEGUI_H
#define POLYGUI_AMROUTEGUI_H

#include "PolyAM/AMRoute.h"
#include "AMEntityGui.h"
#include "PolyGUI/poly_gui.h"


namespace polygui{

    class AMRouteGui : public AMEntityGui { 
    public:
        AMRouteGui(std::string name,polyam::AMEntity* entity);
        ~AMRouteGui()=default;

        virtual void draw() override;
        virtual void show(bool is_show) override;

       

    protected:
      
       
       
    };
}


#endif
