#pragma once 
#ifndef POLYAM_AMVOLUME_H
#define POLYAM_AMVOLUME_H

#include "AMEntity.h"
#include "AMUtils.h"
#include "AMMesh.h"
#include "AMSlicer.h"

namespace polyam {

    class AMVolume : public AMEntity {
    public:
        AMVolume(std::string name);
        virtual ~AMVolume() = default;

        virtual std::string getName() const override;
        virtual std::any getProperty(const std::string& name) override;
        virtual void setProperty(const std::string& name, const std::any& value) override;

        //virtual void draw() override;
       
        virtual void regesterAlgo(ALGO_TYPE algo_type) override;
         virtual void setEnabled(bool enable) override;
        virtual bool isEnabled() override;
        virtual void remove() override;
         virtual ENTITY_TYPE getType() override {return ENTITY_TYPE::AM_VOLUME;};
        private:
    
    };



}


#endif
