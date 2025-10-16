
#include "PolyCore/poly_geom.h"


namespace polycore {

    PolyGeom::PolyGeom(const std::string& name) : m_name(name),m_structure(nullptr)
    {

    }

    // PolyGeom::~PolyGeom() 
    // {      
    // }

    
    void PolyGeom::setEnabled(bool enable)
    {
        if(m_structure->isEnabled() != enable){
            m_structure->setEnabled(enable);
        }
    }
    bool PolyGeom::isEnabled()
    {
        return m_structure->isEnabled();
    }
    void PolyGeom::remove()
    {
        
        if(m_structure)
        {
            m_structure->remove();
        }
        m_structure = nullptr;
    }
   
    // Additional methods can be added here if needed

}  // namespace polycore