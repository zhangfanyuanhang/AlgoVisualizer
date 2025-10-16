
#include "PolyGUI/AMRegionGui.h"

namespace polygui {

     AMRegionGui::AMRegionGui(std::string name,polyam::AMEntity* entity):AMEntityGui(name,entity) {
        

    }
    void AMRegionGui::draw() {
        if(!m_show)
            return ;
        if(ImGui::Begin(m_name.c_str(),&m_show)){
           
        }
        ImGui::End();
    }
    void AMRegionGui:: show(bool is_show) {
        m_show = is_show;
    }
 
    
}