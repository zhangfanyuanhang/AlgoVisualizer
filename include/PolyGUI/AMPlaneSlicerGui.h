# pragma once

#ifndef POLYGUI_PLANE_SLICER_GUI_H
#define POLYGUI_PLANE_SLICER_GUI_H

#include "polygui/algo_gui.h"
#include "PolyAM/AMParameter.h"


namespace polygui
{ 
    class AMPlaneSlicerGui:public AlgoGui
    { 
        public:
        AMPlaneSlicerGui(const std::string& name,polyam::AMEntity* entity);
        virtual ~AMPlaneSlicerGui()=default;

        virtual void draw() override;
        virtual void show(bool is_show) override;
      
        private:
        void draw_slicing_page();
        void draw_layer_slicing_page();
        void draw_plane_slicing_page();

        private:
       

    };

}




#endif
