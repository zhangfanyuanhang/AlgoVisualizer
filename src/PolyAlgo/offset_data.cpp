#include "PolyAlgo/offset_data.h"
#include "PolyCore/tri_mesh.h"
#include "PolyCore/quad_mesh.h"

namespace polyalgo
{

    void SurfaceOffsetData::getData(std::unique_ptr<polycore::PolyMesh>& positive_mesh,std::unique_ptr<polycore::PolyMesh>& negative_mesh) 
    {
    
        if(m_positive_vertices.rows() == 0 || m_positive_faces.rows() == 0) {
            positive_mesh = nullptr;
        }else{
            int cols = m_positive_vertices.cols();
            if(cols == 3) {
                positive_mesh = std::make_unique<polycore::TriMesh>( m_name+"_positive", m_positive_vertices, m_positive_faces);
            }
            if(cols == 4){
                positive_mesh = std::make_unique<polycore::QuadMesh>(m_name+"_positive", m_positive_vertices, m_positive_faces);
            }
        }

        
        if(m_negative_vertices.rows() == 0 || m_negative_faces.rows() == 0) {
            negative_mesh = nullptr;
        }else{
            int cols = m_negative_vertices.cols();
            if(cols == 3) {
                negative_mesh = std::make_unique<polycore::TriMesh>( m_name+"_negative", m_negative_vertices, m_negative_faces);
            }
            if(cols == 4){
                negative_mesh = std::make_unique<polycore::QuadMesh>(m_name+"_negative", m_negative_vertices, m_negative_faces);
            }
        }

        
    }

}