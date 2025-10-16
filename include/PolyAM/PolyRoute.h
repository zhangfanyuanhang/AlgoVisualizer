
#pragma once

#ifndef POLY_ROUTE_H
#define POLY_ROUTE_H    

#include "AMRoute.h"
#include "PolyCore/poly_line.h"

namespace polyam {

    class PolyRoute :public AMRoute {
    public:
        PolyRoute(std::string name,std::unique_ptr<polycore::Polyline>& poly_line);
         ~PolyRoute() override = default;
        virtual void setProperty(const std::string& name, const std::any& value)override;
        virtual std::any getProperty(const std::string& name)override;
        virtual std::string getName() const override {return m_name;};
        virtual void setEnabled(bool enable) override;
        virtual bool isEnabled() override;
        virtual void remove() override;

    private:
        std::unique_ptr<polycore::Polyline> m_polyline;
    };

} // namespace polycore

#endif // POLY_ROUTE_H