
#include "PolyAM/AMVolume.h"
#include "PolyGUI/poly_gui.h"
#include "PolyGUI/AMVolumeGui.h"
#include "PolyAM/AMPlaneSlicer.h"
#include "PolyAM/AMTree.h"




namespace polyam {
    AMVolume::AMVolume(std::string name):AMEntity(name){

    }
    void AMVolume::setProperty(const std::string& name, const std::any& value)
    {
        m_properties[name] = value;
    }
    std::any AMVolume::getProperty(const std::string& name)
    {
        return m_properties[name];
    }
     std::string AMVolume::getName() const
     {
        return m_name;
     }
    
    void AMVolume::regesterAlgo(ALGO_TYPE algo_type)
    {
        
    }
    void AMVolume::setEnabled(bool enable) 
      {
        
      }
     bool AMVolume::isEnabled() 
     {
       return false;
     }
     void AMVolume::remove() {
        
    }

}