#pragma once

#ifndef POLYAM_AMROUTE_H
#define POLYAM_AMROUTE_H

#include <string>
#include <map>
#include <memory>
#include "AMEntity.h"

namespace polyam {
    class AMRoute : public AMEntity {
    public:
       
        AMRoute(std::string name);
        ~AMRoute() override = default;

      template<typename T>
      void addData(const T& router){};

      virtual std::string getName() const override {return m_name;};
      virtual void setProperty(const std::string& name, const std::any& value)override;
      virtual std::any getProperty(const std::string& name)override;
      
      virtual void regesterAlgo(ALGO_TYPE algo_type) override;

      virtual void setEnabled(bool enable)=0 ;
      virtual bool isEnabled()=0 ;
      virtual void remove() =0;
       virtual ENTITY_TYPE getType() override {return ENTITY_TYPE::AM_ROUTE;};

    };
}  // namespace polycore

#endif // AM_ROUTE_H