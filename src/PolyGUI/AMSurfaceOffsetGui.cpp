#include "PolyGUI/AMSurfaceOffsetGui.h"
#include "PolyGUI/poly_gui.h"
#include "PolyAM/AMParameter.h"
#include "PolyAM/AMEntity.h"


namespace polygui { 
    AMSurfaceOffsetGui::AMSurfaceOffsetGui(const std::string& name,polyam::AMEntity* entity) : AlgoGui(name,entity)
     {
        m_parameter = std::make_unique<polyam::AMSurfaceOffsetParam>(name);
     }
    void AMSurfaceOffsetGui::draw() {
        
        if (!m_show) return;

        ImGui::Begin((m_name +":SurfaceOffset").c_str(),&m_show);
       
        m_parameter->m_isValid = true;
        ImGui::Text("Offset Configuration");
        ImGui::Separator();
        ImGui::Text("VoxelSize");
        ImGui::SameLine();
        ImGui::InputFloat("##VoxelSize", &dynamic_cast<polyam::AMSurfaceOffsetParam*>(m_parameter.get())->m_voxel_size);
        ImGui::Text("BandWidth");
        ImGui::SameLine();
        ImGui::InputFloat("##BandWidth", &dynamic_cast<polyam::AMSurfaceOffsetParam*>(m_parameter.get())->m_band_width);

        ImGui::Separator();
        ImGui::Text("Offset Parameters");
        ImGui::Separator();
        ImGui::Text("OffsetStep");
        ImGui::SameLine();
        ImGui::InputFloat("##OffsetStep", &dynamic_cast<polyam::AMSurfaceOffsetParam*>(m_parameter.get())->m_offset_step);
        if(dynamic_cast<polyam::AMSurfaceOffsetParam*>(m_parameter.get())->m_offset_step < -0.001){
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
        ImGui::InputFloat("##StartHeight", &dynamic_cast<polyam::AMSurfaceOffsetParam*>(m_parameter.get())->m_start_height);
        ImGui::Text("EndHeight");
        ImGui::SameLine();
        ImGui::InputFloat("##EndHeight", &dynamic_cast<polyam::AMSurfaceOffsetParam*>(m_parameter.get())->m_end_height);

        if(dynamic_cast<polyam::AMSurfaceOffsetParam*>(m_parameter.get())->m_end_height <
            dynamic_cast<polyam::AMSurfaceOffsetParam*>(m_parameter.get())->m_start_height){
            ImVec4 error_color(1.0f, 0.3f, 0.3f, 1.0f); 
            ImGui::SameLine();
            ImGui::TextColored(error_color, "ERROR");
            if (ImGui::IsItemHovered()) {
                ImGui::SetTooltip("The value of EndHeight must be greater than StartHeight");
            }
            m_parameter->m_isValid = false;
        }
        ImGui::Separator();

        if (ImGui::Button("Offset")) {
            if(!m_parameter->m_isValid)
            {
               g_logger->addLog("Invalid offset parameters.\n");
            }else{
                m_entity->run();
            }
        }

        ImGui::End();

    }

    void AMSurfaceOffsetGui::show(bool is_show) {
       m_show = is_show;
    }
}

