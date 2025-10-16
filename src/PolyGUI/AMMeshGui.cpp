
#include "PolyGUI/AMMeshGui.h"

namespace polygui {

     AMMeshGui::AMMeshGui(std::string name,polyam::AMEntity* entity):AMEntityGui(name,entity) {
       
    }
    void AMMeshGui::draw() {
        if(!m_show)
            return ;
        if(ImGui::Begin(m_name.c_str(),&m_show)){
            
        }
        ImGui::End();
    }
    void AMMeshGui:: show(bool is_show) {
        m_show = is_show;
    }
        
   

}