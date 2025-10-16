#include "PolyAM/AMRoute.h"
#include "PolyGUI/AMRouteGui.h" 

namespace polyam {

    AMRoute::AMRoute(std::string name):AMEntity(name)
    {
        m_gui = std::make_unique<polygui::AMRouteGui>(name,this);
    }
   
    void AMRoute::setProperty(const std::string& name, const std::any& value)
    {
        m_properties[name] = value;
    }
    std::any AMRoute::getProperty(const std::string& name)
    {
        return m_properties[name];
    }
    void AMRoute::regesterAlgo(ALGO_TYPE algo_type) 
    {

    }
    
}