#include "PolyAM/AMRegion.h"  
#include "PolyGUI/AMRegionGui.h"
#include "PolyAM/AMTree.h"
#include "PolyAM/AMSkeleton2d.h"
#include "PolyAM/AMDecomposition2d.h"

namespace polyam {
    
    AMRegion::AMRegion(std::string name):AMEntity(name)
    {
         m_gui = std::make_unique<polygui::AMRegionGui>(name,this);
    }
   

    void AMRegion::setProperty(const std::string& name, const std::any& value)
    {
        m_properties[name] = value;
    }
    std::any AMRegion::getProperty(const std::string& name)
    {
        return m_properties[name];
    }
    void AMRegion::regesterAlgo(ALGO_TYPE algo_type) 
    {
        switch (algo_type)
        {
        case ALGO_TYPE::SKELETON2D:
            m_algo =std::make_unique<AMSkeleton2D>(this);
            break;
        case ALGO_TYPE::DECOMPOSITION2D:
            m_algo =std::make_unique<AMDecomposition2D>(this);
            break;

        default:
            m_algo = nullptr;
            break;
        }
    }
   
   
}