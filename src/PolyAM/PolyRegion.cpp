#include "PolyAM/PolyRegion.h"

namespace polyam {
    // Implementations of PolyCurveRegion functions
    PolyRegion::PolyRegion(std::string name,std::unique_ptr<polycore::Polygon>& poly_curve) : AMRegion(name) {
        // Initialize the region with default values if needed
        m_border_curve = std::move(poly_curve);
        m_border_curve->registerGeom(name);
    }
    
    void PolyRegion::setProperty(const std::string& name, const std::any& value)
    {
        m_properties[name] = value;
    }
    std::any PolyRegion::getProperty(const std::string& name)
    {
        assert(m_properties.find(name) != m_properties.end());
        return m_properties[name];
    }
   void PolyRegion::setEnabled(bool enable) {
        if(m_border_curve) {
            m_border_curve->setEnabled(enable);
        }
    }
    bool PolyRegion::isEnabled() {
        return m_border_curve->isEnabled();
    }
    void PolyRegion::remove() {
        if(m_border_curve) {
            m_border_curve->remove();
        }
        m_border_curve.reset();
    }
}