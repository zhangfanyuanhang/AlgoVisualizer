
#include "PolyGUI/AMLayerGui.h"

namespace polygui {

     AMLayerGui::AMLayerGui(std::string name,polyam::AMEntity* entity):AMEntityGui(name,entity) {
        

    }
    void AMLayerGui::draw() {
        if(!m_show)
            return ;
        if(ImGui::Begin(m_name.c_str(),&m_show)){
           
        }
        ImGui::End();
    }
    void AMLayerGui:: show(bool is_show) {
        m_show = is_show;
    }
    
    
}