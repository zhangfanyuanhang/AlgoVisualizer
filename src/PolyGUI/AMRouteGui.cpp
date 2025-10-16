
#include "PolyGUI/AMRouteGui.h"

namespace polygui {

     AMRouteGui::AMRouteGui(std::string name,polyam::AMEntity* entity):AMEntityGui(name,entity) {
        

    }
    void AMRouteGui::draw() {
        if(!m_show)
            return ;
        if(ImGui::Begin(m_name.c_str(),&m_show)){
           
        }
        ImGui::End();
    }
    void AMRouteGui:: show(bool is_show) {
        m_show = is_show;
    }
 
    
}