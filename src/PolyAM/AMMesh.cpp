
#include "PolyAM/AMMesh.h"
#include "PolyGUI/AMMeshGui.h"
#include "PolyAM/AMPlaneSlicer.h"
#include "PolyAM/AMSurfaceOffset.h"
#include "PolyAM/AMSurfaceSlicer.h"

namespace polyam
{
    AMMesh::AMMesh(std::string name,std::unique_ptr<polycore::PolyMesh>& mesh):AMEntity(name)
    {
        m_mesh = std::move(mesh);
        m_mesh->registerGeom(name);
        m_gui = std::make_unique<polygui::AMMeshGui>(name,this);
        m_algo = nullptr;
    }
    void AMMesh::setProperty(const std::string& name, const std::any& value)
    {
        m_properties[name] = value;
    }
    std::any AMMesh::getProperty(const std::string& name)
    {
        return m_properties[name];
    }
    polycore::PolyMesh* AMMesh::getMesh() 
    {
        return m_mesh.get();
    }
    
     std::string AMMesh::getName() const
     {
        return m_name;
     }

      void AMMesh::setEnabled(bool enable) 
      {
        m_mesh->setEnabled(enable);
      }
     bool AMMesh::isEnabled() 
     {
       return m_mesh->isEnabled();
     }
   
    void AMMesh::remove() {
        if(m_mesh) {
            m_mesh->remove();
        }
        m_mesh.reset();
    }
     void AMMesh::regesterAlgo(ALGO_TYPE algo_type) 
     {
        switch (algo_type)
        {
        case ALGO_TYPE::PLANE_SLICER:
            m_algo =std::make_unique<AMPlaneSlicer>(this);
            break;
        case ALGO_TYPE::SURFACE_SLICER:
            m_algo =std::make_unique<AMSurfaceSlicer>(this);
            break;
        case ALGO_TYPE::SURTACE_OFFSET:
            m_algo =std::make_unique<AMSurfaceOffset>(this);
            break;
        default:
            m_algo = nullptr;
            break;
        }
     }
          
}