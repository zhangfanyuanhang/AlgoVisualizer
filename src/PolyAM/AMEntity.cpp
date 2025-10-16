#include "PolyAM/AMEntity.h" 
#include "PolyAM/AMTree.h"

namespace polyam {
    // Implementations of virtual functions will be provided in derived classes
    AMEntity::AMEntity(std::string name):m_name(name)
    {
        // m_mouseEvent = nullptr;
    }

    void AMEntity::setProperty(const std::string& name, const std::any& value)
    {
        m_properties[name] = value;
    }
    std::any AMEntity::getProperty(const std::string& name)
    {
        return m_properties[name];
    }
    
    void AMEntity::draw()
    {
        m_gui->draw();
        if(nullptr!=m_algo){
             m_algo->draw();
        }
    }
    ALGO_TYPE AMEntity::getAlgoType() 
    {
        if(nullptr!=m_algo){
            return m_algo->getType();
        }
        return ALGO_TYPE::ALGO_UNKNOWN;
    }
}