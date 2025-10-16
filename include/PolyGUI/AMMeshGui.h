#pragma once

#ifndef POLYGUI_AMMESH_GUI_H
#define POLYGUI_AMMESH_GUI_H

#include "PolyAM/AMMesh.h"
#include "AMEntityGui.h"
#include "PolyGUI/poly_gui.h"

namespace polygui {

class AMMeshGui : public AMEntityGui { 
    public:
        AMMeshGui(std::string name,polyam::AMEntity* entity);
        ~AMMeshGui()=default;

        virtual void draw() override;
        virtual void show(bool is_show) override;

       

    private:



       
    };
}


#endif
