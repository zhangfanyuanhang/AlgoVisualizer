#pragma once

#ifndef POLYGUI_AMENTITYGUI_H
#define POLYGUI_AMENTITYGUI_H

#include "am_gui.h"
#include "PolyAM/AMParameter.h"
#include "PolyAM/AMUtils.h"

namespace polyam{

    class AMEntity;
}

namespace polygui{

    class AMEntityGui : public AMGUI { 
        public:
        AMEntityGui(std::string name,polyam::AMEntity* entity):AMGUI(name),m_entity(entity) {}
;
        ~AMEntityGui()=default;

        virtual void draw() =0;
        virtual void show(bool is_show) =0;

       protected:
        polyam::AMEntity* m_entity;
    };
}


#endif
