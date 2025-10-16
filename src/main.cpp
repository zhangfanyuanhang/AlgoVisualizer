#include <iostream>
#include <polyscope/polyscope.h>
#include <polyscope/surface_mesh.h>
#include "PolyCore/poly_core.h"
#include "PolyCore/tri_mesh.h"
#include "PolyGUI/poly_gui.h"
#include <polyscope/curve_network.h>
#include "PolyAM/AMPrinter.h"
#include "PolyGUI/mouse_event.h"


int main() {
    
    // 使用 Polyscope 显示三角网格模型
    polyscope::init(); 

    polyscope::state::userCallback = []() {
       
        ImGui::Text("Application Stats");
        ImGui::Text("Application Version: %s", "0.1.0");
        ImGui::Separator();
        ImGui::Text(polygui::g_infos.c_str());
        
        polygui::g_logger->draw("Log Informations");

        polyam::g_printer->draw();
       
    };

    polyscope::show();
    
    return 0;
}