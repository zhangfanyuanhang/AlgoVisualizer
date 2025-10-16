

#include "PolyGUI/AMSkeleton2dGui.h"
#include "PolyGUI/poly_gui.h"
#include "PolyAM/AMParameter.h"
#include "PolyAM/AMEntity.h"


namespace polygui { 
    AMSkeleton2DGui::AMSkeleton2DGui(const std::string& name,polyam::AMEntity* entity) : AlgoGui(name,entity)
     {
        m_parameter = std::make_unique<polyam::AMSkeleton2DParam>(name);
     }
    void AMSkeleton2DGui::draw() {
        
        if (!m_show) return;

        ImGui::Begin((m_name +":Skeleton").c_str(),&m_show);
       
        m_parameter->m_isValid = true;
        ImGui::Separator();
        ImGui::Text("PruneFactor");
        ImGui::SameLine();
        ImGui::InputFloat("##PruneFactor", &dynamic_cast<polyam::AMSkeleton2DParam*>(m_parameter.get())->m_prune_factor);
        ImGui::Separator();

        if (ImGui::Button("Skeleton")) {
            if(!m_parameter->m_isValid)
            {
               g_logger->addLog("Invalid offset parameters.\n");
            }else{
                m_entity->run();
            }
        }

        ImGui::End();

    }

    void AMSkeleton2DGui::show(bool is_show) {
       m_show = is_show;
    }
}

