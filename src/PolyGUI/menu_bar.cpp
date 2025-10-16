#include "PolyGUI/menu_bar.h"
#include <iostream>

#include "PolyUtils/file_dialog.h"

#include "PolyCore/poly_core.h"
#include "imgui/imgui.h"

#include "imgui/imgui_internal.h"
#include <polyscope/polyscope.h>
#include "PolyAlgo/poly_algo.h"
#include "PolyUtils/file_read.h"
#include "PolyGUI/poly_gui.h"
#include "PolyAM/AMUtils.h"
#include "PolyAM/AMEntity.h"

namespace polygui {

    void MenuBar::draw() {
       
    }
    void MenuBar::show(bool is_show) {
        // This method can be overridden in derived classes
        // to provide specific showing functionality for different menu types.
    }
    void MenuBar::draw(polyam::AMEntity* entity)
    {
        createImGuiMenuBar();
        createAlgoMenuItems(entity);
       
    }

    void MenuBar::createImGuiMenuBar() {
    // Set the position of the toolbar window to the top-right corner
    ImGui::SetNextWindowPos(ImVec2(10, 10)); 
    // Set the size of the toolbar window dynamically
    // Y direction: Full window height
    // X direction: Initial width of 300, adjustable by user
    ImGui::SetNextWindowSize(ImVec2(300, ImGui::GetIO().DisplaySize.y), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Toolbar", nullptr)) {
       
        // if (ImGui::Button("File")) {
        //     ImGui::OpenPopup("File Menu");
        // }
        // if (ImGui::BeginPopup("File Menu")) {
        //     // Add File menu items here
        //     if(ImGui::MenuItem("Open", nullptr, nullptr, true)){
        //         std::string filePath = polyutils::FileDialog::openFileDialog();
        //         if (!filePath.empty()) { 
        //             polyutils::FileRead::create(filePath)->read(filePath);
        //         }
        //     }
        //     ImGui::Separator();
        //     if(ImGui::MenuItem("Save", nullptr, nullptr, true)){

        //     }
        //     ImGui::EndPopup();
        // }
        if (ImGui::Button("Open")) {
            std::string filePath = polyutils::FileDialog::openFileDialog();
            if (!filePath.empty()) { 
                polyutils::FileRead::create(filePath)->read(filePath);
            }  
        }
        // Add vertical separator after File group
        ImGui::SameLine(0, 10); // Add spacing before separator
        ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
        ImGui::SameLine(0, 10); // Add spacing after separator
        
        // Setting group: Polyscope and Structure buttons
        //static bool showPolyscope = false;
        if (ImGui::Button("Settings")) {
            m_showPolyscope = !m_showPolyscope;
            polyscope::options::buildDefaultGuiPanelsPolyscope = m_showPolyscope;

            
        }
        ImGui::SameLine(0, 10); // Add spacing before separator
        ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
        ImGui::SameLine(0, 10); // Add spacing after separator
        //static bool showStructure = false;
        if (ImGui::Button("Structure")) {
            m_showStructure = !m_showStructure;
            polyscope::options::buildDefaultGuiPanelsStructure = m_showStructure;
            
        }


        ImGui::End();
    }
   
}

 void MenuBar::createAlgoMenuItems(polyam::AMEntity* entity)
{
     if(nullptr!=entity){
        if (ImGui::Begin("Toolbar", nullptr))
            {
            if(polyam::ENTITY_TYPE::AM_MESH == entity->getType()){
                ImGui::SameLine(0, 10);
                ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
                ImGui::SameLine(0, 10);
                if (ImGui::Button("PlaneSlicer")){
                    entity->regesterAlgo(polyam::ALGO_TYPE::PLANE_SLICER);
                }
                ImGui::SameLine(0, 10);
                ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
                ImGui::SameLine(0, 10);
                if (ImGui::Button("SurfaceOffset")) {
                    entity->regesterAlgo(polyam::ALGO_TYPE::SURTACE_OFFSET); 
                }
                ImGui::SameLine(0, 10);
                ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
                ImGui::SameLine(0, 10);
                if (ImGui::Button("SurfaceSlicer")) {
                    entity->regesterAlgo(polyam::ALGO_TYPE::SURFACE_SLICER);
                }
                
            }
            if(polyam::ENTITY_TYPE::AM_REGION == entity->getType()){
                ImGui::SameLine(0, 10);
                ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
                ImGui::SameLine(0, 10);
                if (ImGui::Button("Skeleton2D")){
                    entity->regesterAlgo(polyam::ALGO_TYPE::SKELETON2D); 
                }
                
                ImGui::SameLine(0, 10);
                ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
                ImGui::SameLine(0, 10);
                if (ImGui::Button("Decomposition2D")){
                    entity->regesterAlgo(polyam::ALGO_TYPE::DECOMPOSITION2D); 
                }
            }
            ImGui::End();
        }
    }
}

} // namespace polygui