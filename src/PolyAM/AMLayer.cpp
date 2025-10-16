
#include "PolyAM/AMLayer.h"
#include "PolyGUI/AMLayerGUI.h"
#include "PolyAM/AMTree.h"
#include "PolyGUI/poly_gui.h"

namespace polyam
{
    AMLayer::AMLayer(std::string name):AMEntity(name)
    {
         m_gui = std::make_unique<polygui::AMLayerGui>(name,this);
    }
    void AMLayer::setProperty(const std::string& name, const std::any& value)
    {
        m_properties[name] = value;
    }
    std::any AMLayer::getProperty(const std::string& name)
    {
        return m_properties[name];
    }
     std::string AMLayer::getName() const
     {
        return m_name;
     }
     void AMLayer::regesterAlgo(ALGO_TYPE algo_type) 
    {

    }
      void AMLayer::setEnabled(bool enable) 
      {
      }
     bool AMLayer::isEnabled() 
     {
       return false;
     }
    
      void AMLayer::remove() {
       
    }
}