#include "PolyAM/MeshRegion.h"  // 修改为小写字母和下划线分隔

namespace polyam {
    // Implementations of PolyMeshRegion functions
    MeshRegion::MeshRegion(std::string name,std::unique_ptr<polycore::PolyMesh>& mesh) : AMRegion(name) {
        m_mesh = std::move(mesh);
        m_mesh->registerGeom(name);
    }
    void MeshRegion::setProperty(const std::string& name, const std::any& value)
    {
        m_properties[name] = value;
    }
    std::any MeshRegion::getProperty(const std::string& name)
    {
        return m_properties[name];
    }
    void MeshRegion::setEnabled(bool enable)
    {
        m_mesh->setEnabled(enable);
    }
    bool MeshRegion::isEnabled()
    {
        return m_mesh->isEnabled();
    }
    void MeshRegion::remove()
    {
        m_mesh->remove();
    }
    

}