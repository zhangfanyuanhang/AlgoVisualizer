#pragma once

#ifndef POLYGUI_AMOBJECTGUI_H
#define POLYGUI_AMOBJECTGUI_H

#include "PolyAM/AMVolume.h"
#include "AMEntityGui.h"
#include "PolyGUI/poly_gui.h"


namespace polygui{

    class AMVolumeGui : public AMEntityGui { 
    public:
        AMVolumeGui(std::string name,polyam::AMEntity* entity);
        ~AMVolumeGui()=default;

        virtual void draw() override;
        virtual void show(bool is_show) override;

      
    private:

       

    protected:
       
       
       
    };
}


#endif
