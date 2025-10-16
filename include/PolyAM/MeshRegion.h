// PolyMeshRegion.h
#ifndef POLYAM_MESHREGION_H
#define POLYAM_MESHREGION_H

#include "AMregion.h"
#include <vector>  // 添加此行以引入 std::vector
#include "PolyCore/poly_mesh.h"


namespace polyam {
    class MeshRegion : public AMRegion {
    public:
        MeshRegion(std::string name,std::unique_ptr<polycore::PolyMesh>& mesh);
        ~MeshRegion() override = default;
        virtual void setProperty(const std::string& name, const std::any& value)override;
        virtual std::any getProperty(const std::string& name)override;
        virtual void setEnabled(bool enable) override;
        virtual bool isEnabled() override;
        virtual void remove() override;
        virtual ENTITY_TYPE getType() override {return ENTITY_TYPE::AM_MESH;};
        virtual std::string getName() const override {return m_name;};
        const polycore::PolyMesh* getMesh() const {return m_mesh.get();}
    private:
        std::unique_ptr<polycore::PolyMesh> m_mesh;
    };
}  // namespace polycore

#endif // MESH_REGION_H