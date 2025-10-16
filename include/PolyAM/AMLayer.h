
#pragma once

#ifndef POLYAM_AMLAYER_H
#define POLYAM_AMLAYER_H

#include "AMEntity.h"
#include "PolyCore/poly_plane.h"

namespace polyam
{
    class AMLayer : public AMEntity
    {
    public:
        AMLayer(std::string name);
        virtual std::string getName() const override;
        virtual std::any getProperty(const std::string& name) override;
        virtual void setProperty(const std::string& name, const std::any& value) override;
        virtual ~AMLayer() = default;
        //virtual void draw() override;
        virtual void setEnabled(bool enable) override;
        virtual bool isEnabled() override;
        virtual void remove() override;
        virtual void regesterAlgo(ALGO_TYPE algo_type) override;
        virtual ENTITY_TYPE getType() override {return ENTITY_TYPE::AM_LAYER;};
    private:
        std::unique_ptr<polycore::PolyPlane> m_plane;

    };
}

#endif
