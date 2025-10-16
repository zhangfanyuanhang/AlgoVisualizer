#pragma once

#ifndef POLYGUI_ALGO_GUI_H
#define POLYGUI_ALGO_GUI_H

#include "am_gui.h"
#include "PolyAM/AMParameter.h"

namespace polyam
{
    class AMEntity;
}


namespace polygui
{ 
    class AlgoGui:public AMGUI
    { 
        public:
        AlgoGui(const std::string& name,polyam::AMEntity* entity) ;
        virtual ~AlgoGui()=default;

        virtual void draw() = 0;
        virtual void show(bool is_show) = 0;

        polyam::AMParameter* getParam() {return m_parameter.get();};
        protected:
        std::unique_ptr<polyam::AMParameter> m_parameter;
        polyam::AMEntity* m_entity;
    };

}


#endif
