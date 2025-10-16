
#pragma once

#ifndef POLYAM_AMMESH_H
#define POLYAM_AMMESH_H

#include <memory>
#include "AMEntity.h"
#include "PolyCore/poly_mesh.h"
#include "AMUtils.h"
#include "AMSlicer.h"



namespace polyam{
    class AMMesh : public AMEntity{
    public:
        AMMesh(std::string name,std::unique_ptr<polycore::PolyMesh>& mesh);
        ~AMMesh() = default;
        
        void setProperty(const std::string& name, const std::any& value) override;
        std::any getProperty(const std::string& name) override;
        std::string getName() const override;
        polycore::PolyMesh* getMesh();
        virtual void regesterAlgo(ALGO_TYPE algo_type) override;
        virtual void setEnabled(bool enable) override;
        virtual bool isEnabled() override;
        virtual void remove() override;
        //virtual void draw()override;
         virtual ENTITY_TYPE getType() override {return ENTITY_TYPE::AM_MESH;};
    protected:
       std::unique_ptr<polycore::PolyMesh> m_mesh;
    
    };

}
#endif
