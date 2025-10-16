

#include "PolyGUI/AMDecomposition2dGui.h"
#include "PolyGUI/poly_gui.h"
#include "PolyAM/AMParameter.h"
#include "PolyAM/AMEntity.h"


namespace polygui { 
    AMDecomposition2DGui::AMDecomposition2DGui(const std::string& name,polyam::AMEntity* entity) : AlgoGui(name,entity)
     {
        m_parameter = std::make_unique<polyam::AMDecomposition2DParam>(name);
     }
    void AMDecomposition2DGui::draw() {
        
        if (!m_show) return;

        ImGui::Begin((m_name +":Decomosition").c_str(),&m_show);
       
        m_parameter->m_isValid = true;
        ImGui::Separator();
        ImGui::Text("DecopmFactor");
        ImGui::SameLine();
        ImGui::InputFloat("##DecopmFactor", &dynamic_cast<polyam::AMDecomposition2DParam*>(m_parameter.get())->m_decomp_factor);
        ImGui::Separator();

        if (ImGui::Button("Decomosition")) {
            if(!m_parameter->m_isValid)
            {
               g_logger->addLog("Invalid offset parameters.\n");
            }else{
                m_entity->run();
            }
        }

        ImGui::End();

    }

    void AMDecomposition2DGui::show(bool is_show) {
       m_show = is_show;
    }
}

