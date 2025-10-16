// PolyCurveRegion.h
#ifndef POLYAM_POLYREGION_H
#define POLYAM_POLYREGION_H

#include "PolyAM/AMregion.h"
#include "PolyCore/poly_gon.h"
#include <vector>  // 添加此行以支持 std::vector

namespace polyam {
    class PolyRegion : public AMRegion {
    public:
        PolyRegion(std::string name,std::unique_ptr<polycore::Polygon>& poly_curve);
        ~PolyRegion() override = default;
        virtual void setProperty(const std::string& name, const std::any& value)override;
        virtual std::any getProperty(const std::string& name)override;
        virtual std::string getName() const override {return m_name;};
        virtual void setEnabled(bool enable) override;
        virtual bool isEnabled() override;
        virtual void remove() override;

        polycore::Polygon* getPolygon() {return m_border_curve.get();}
    private:
        std::unique_ptr<polycore::Polygon> m_border_curve;  // 存储边界曲线
    };
}  // namespace polycore

#endif // POLY_REGION_H