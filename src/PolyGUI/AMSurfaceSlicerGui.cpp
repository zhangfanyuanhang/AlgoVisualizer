#include "PolyGUI/AMSurfaceSlicerGui.h"
#include "PolyAM/AMParameter.h"
#include "PolyGUI/poly_gui.h"
#include "PolyAM/AMEntity.h"

#include "PolyAM/AMPrinter.h"

namespace polygui {
    AMSurfaceSlicerGui::AMSurfaceSlicerGui(const std::string& name,polyam::AMEntity* entity) : AlgoGui(name,entity)
    {
        m_parameter = std::make_unique<polyam::AMSurfaceSliceParam>(name);
    }
    AMSurfaceSlicerGui::~AMSurfaceSlicerGui()
    {
    }
    void AMSurfaceSlicerGui::draw()
    {
        if (!m_show) return;

        ImGui::Begin((m_name +":SurfaceSlicer").c_str(),&m_show);
        draw_slicing_page();
        ImGui::End();
    }
    void AMSurfaceSlicerGui::show(bool is_show)
    {
        m_show = is_show;
    }
    void AMSurfaceSlicerGui::draw_slicing_page()
    {
        draw_layer_slicing_page();
        draw_surface_slicing_page();
    }
    void AMSurfaceSlicerGui::draw_layer_slicing_page()
    {
        m_parameter->m_isValid = true;
        ImGui::Text("SurfaceSlicing Parameters");
        ImGui::Separator();
        ImGui::Text("SurfaceSlicingThickness");
        ImGui::SameLine();
        ImGui::InputFloat("##SurfaceSlicingThickness", &dynamic_cast<polyam::AMLayerSliceParam*>(m_parameter.get())->m_thickness);
        if(dynamic_cast<polyam::AMLayerSliceParam*>(m_parameter.get())->m_thickness < -0.001){
            ImVec4 error_color(1.0f, 0.3f, 0.3f, 1.0f); 
            ImGui::SameLine();
            ImGui::TextColored(error_color, "SurfaceSlicingERROR");
            if (ImGui::IsItemHovered()) {
                ImGui::SetTooltip("The value of Thickness must be greater than %.2f", 0.0);
            }
            m_parameter->m_isValid = false;
        }
        ImGui::Text("SurfaceSlicingStartHeight");
        ImGui::SameLine();
        ImGui::InputFloat("##SurfaceSlicingStartHeight", &dynamic_cast<polyam::AMLayerSliceParam*>(m_parameter.get())->m_start_height);
        ImGui::Text("SurfaceSlicingEndHeight");
        ImGui::SameLine();
        ImGui::InputFloat("##SurfaceSlicingEndHeight", &dynamic_cast<polyam::AMLayerSliceParam*>(m_parameter.get())->m_end_height);

        if(dynamic_cast<polyam::AMLayerSliceParam*>(m_parameter.get())->m_end_height <
            dynamic_cast<polyam::AMLayerSliceParam*>(m_parameter.get())->m_start_height){
            ImVec4 error_color(1.0f, 0.3f, 0.3f, 1.0f); 
            ImGui::SameLine();
            ImGui::TextColored(error_color, "SurfaceSlicingERROR");
            if (ImGui::IsItemHovered()) {
                ImGui::SetTooltip("The value of EndHeight must be greater than StartHeight");
            }
            m_parameter->m_isValid = false;
        }
        ImGui::Separator();
    }
    void AMSurfaceSlicerGui::draw_surface_slicing_page()
    {
        ImGui::Text("Select SurfaceSlicing Mesh: ");
        ImGui::SameLine();
        auto selected_entity = polyam::g_printer->getSelectedEntity();
        if(nullptr != selected_entity && selected_entity->getType() == polyam::ENTITY_TYPE::AM_MESH
            && selected_entity->getName() != m_entity->getName()){
            ImGui::Text("%s", selected_entity->getName().c_str());
            auto mesh = dynamic_cast<polyam::AMMesh*>(selected_entity);
            if(nullptr != mesh){
                dynamic_cast<polyam::AMSurfaceSliceParam*>(m_parameter.get())->m_surface = mesh->getMesh();
            }
        }
        
        ImGui::Separator();
        if (ImGui::Button("SurfaceSlice")) {
            if(!m_parameter->m_isValid)
            {
               g_logger->addLog("Invalid slicing parameters.\n");
            }else{
                m_entity->run();
            }
        }
    }
}

