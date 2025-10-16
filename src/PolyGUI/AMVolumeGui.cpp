
#include "PolyGUI/AMVolumeGui.h"

namespace polygui {

     AMVolumeGui::AMVolumeGui(std::string name,polyam::AMEntity* entity):AMEntityGui(name,entity) {
       
    }
    void AMVolumeGui::draw() {
        if(!m_show)
            return ;
        if(ImGui::Begin(m_name.c_str(),&m_show)){
            
        }
        ImGui::End();
    }
    void AMVolumeGui:: show(bool is_show) {
        m_show=is_show;
    }
   

}