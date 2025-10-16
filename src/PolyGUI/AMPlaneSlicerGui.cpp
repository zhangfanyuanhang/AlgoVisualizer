#include "PolyGUI/AMPlaneSlicerGui.h"
#include "PolyGUI/poly_gui.h"
#include "PolyAM/AMEntity.h"


namespace polygui { 
    AMPlaneSlicerGui::AMPlaneSlicerGui(const std::string& name,polyam::AMEntity* entity) : AlgoGui(name,entity)
     {
            m_parameter = std::make_unique<polyam::AMPlaneSliceParam>(name);
     }
    void AMPlaneSlicerGui::draw() {
        
        if (!m_show) return;

        ImGui::Begin((m_name +":PlaneSlicer").c_str(),&m_show);
        draw_slicing_page();
        ImGui::End();

    }

    void AMPlaneSlicerGui::show(bool is_show) {
       m_show = is_show;
    }

    void AMPlaneSlicerGui::draw_slicing_page(){
        
        draw_layer_slicing_page();
        draw_plane_slicing_page();
    }
    void AMPlaneSlicerGui::draw_layer_slicing_page(){

        m_parameter->m_isValid = true;
        ImGui::Text("Slicing Parameters");
        ImGui::Separator();
        ImGui::Text("Thickness");
        ImGui::SameLine();
        ImGui::InputFloat("##Thickness", &dynamic_cast<polyam::AMLayerSliceParam*>(m_parameter.get())->m_thickness);
        if(dynamic_cast<polyam::AMLayerSliceParam*>(m_parameter.get())->m_thickness < -0.001){
            ImVec4 error_color(1.0f, 0.3f, 0.3f, 1.0f); 
            ImGui::SameLine();
            ImGui::TextColored(error_color, "ERROR");
            if (ImGui::IsItemHovered()) {
                ImGui::SetTooltip("The value of Thickness must be greater than %.2f", 0.0);
            }
            m_parameter->m_isValid = false;
        }
        ImGui::Text("StartHeight");
        ImGui::SameLine();
        ImGui::InputFloat("##StartHeight", &dynamic_cast<polyam::AMLayerSliceParam*>(m_parameter.get())->m_start_height);
        ImGui::Text("EndHeight");
        ImGui::SameLine();
        ImGui::InputFloat("##EndHeight", &dynamic_cast<polyam::AMLayerSliceParam*>(m_parameter.get())->m_end_height);

        if(dynamic_cast<polyam::AMLayerSliceParam*>(m_parameter.get())->m_end_height <
            dynamic_cast<polyam::AMLayerSliceParam*>(m_parameter.get())->m_start_height){
            ImVec4 error_color(1.0f, 0.3f, 0.3f, 1.0f); 
            ImGui::SameLine();
            ImGui::TextColored(error_color, "ERROR");
            if (ImGui::IsItemHovered()) {
                ImGui::SetTooltip("The value of EndHeight must be greater than StartHeight");
            }
            m_parameter->m_isValid = false;
        }
        ImGui::Separator();
    }
    void AMPlaneSlicerGui::draw_plane_slicing_page(){
        ImGui::Text("Normal");
        ImGui::SameLine();
        ImGui::InputFloat3("##Normal",dynamic_cast<polyam::AMPlaneSliceParam*>(m_parameter.get())->m_direction.data());
        ImGui::Text("Point");
        ImGui::SameLine();
        ImGui::InputFloat3("##Point", dynamic_cast<polyam::AMPlaneSliceParam*>(m_parameter.get())->m_origin.data());
        ImGui::Separator();
        if (ImGui::Button("Slice")) {
            if(!m_parameter->m_isValid)
            {
               g_logger->addLog("Invalid slicing parameters.\n");
            }else{
                m_entity->run();
            }
        }
    }

}

