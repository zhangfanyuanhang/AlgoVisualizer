
#include "PolyAM/PolyRoute.h"

namespace polyam {    
    
    PolyRoute::PolyRoute(std::string name,std::unique_ptr<polycore::Polyline>& poly_line) : AMRoute(name) {
        // Initialize the region with default values if needed
        m_polyline = std::move(poly_line);
        m_polyline->registerGeom(name);
    }
    
    void PolyRoute::setProperty(const std::string& name, const std::any& value)
    {
        m_properties[name] = value;
    }
    std::any PolyRoute::getProperty(const std::string& name)
    {
        assert(m_properties.find(name) != m_properties.end());
        return m_properties[name];
    }
   void PolyRoute::setEnabled(bool enable) {
        if(m_polyline) {
            m_polyline->setEnabled(enable);
        }
    }
    bool PolyRoute::isEnabled() {
        return m_polyline->isEnabled();
    }

    void PolyRoute::remove() {
        if(m_polyline) {
            m_polyline->remove();
        }
        m_polyline.reset();
    }
}