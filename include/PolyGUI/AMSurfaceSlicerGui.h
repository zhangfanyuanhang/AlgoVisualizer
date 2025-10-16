#pragma once
#ifndef POLYGUI_AMSURFACESLICERGUI_H
#define POLYGUI_AMSURFACESLICERGUI_H

#include "polygui/algo_gui.h"
#include "PolyAM/AMParameter.h"

namespace polygui {
    class AMSurfaceSlicerGui : public AlgoGui {
    public:
        AMSurfaceSlicerGui(const std::string& name,polyam::AMEntity* entity);
        ~AMSurfaceSlicerGui() override;
        void draw() override;
        void show(bool is_show) override;
    private:
        void draw_slicing_page();
        void draw_layer_slicing_page();
        void draw_surface_slicing_page();
    };
}
#endif