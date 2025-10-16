#ifndef POLYAM_AMREGION_H
#define POLYAM_AMREGION_H

#include "AMEntity.h"
#include <map>
#include <vector>
#include "PolyCore/poly_vector.h"

namespace polyam {
 
    class AMRegion : public AMEntity {
    public:
        AMRegion(std::string name);
        ~AMRegion() override = default;

      template<typename T>
      void addData(const T& region){};

      virtual std::string getName() const override {return m_name;};
      virtual void setProperty(const std::string& name, const std::any& value)override;
      virtual std::any getProperty(const std::string& name)override;
      
      virtual void regesterAlgo(ALGO_TYPE algo_type) override;

      virtual void setEnabled(bool enable)=0 ;
      virtual bool isEnabled()=0 ;
      virtual void remove() =0;
       virtual ENTITY_TYPE getType() override {return ENTITY_TYPE::AM_REGION;};
      protected:
      
    };
}  // namespace polycore

#endif // AM_REGION_H