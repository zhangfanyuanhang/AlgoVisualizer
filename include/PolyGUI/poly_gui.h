#pragma once

#ifndef POLY_GUI_H
#define POLY_GUI_H  

#include "am_gui.h"
#include "menu_bar.h"
//#include "slicer_gui.h"
#include <polyscope/surface_mesh.h>
#include <polyscope/curve_network.h>
#include "PolyGUI/log_gui.h"

namespace polygui
{
    extern std::string g_infos;
    extern std::unique_ptr<LogGUI> g_logger;
}

#endif // POLY_GUI_H

