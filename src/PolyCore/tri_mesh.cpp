#include "PolyCore/tri_mesh.h"


namespace polycore {
    // Implementations of PolyMesh functions
    TriMesh::TriMesh(const std::string& name,const Eigen::MatrixXd& V, const Eigen::MatrixXi& F)
            : PolyMesh(name, V, F) {
            
            computeFaceNormals();
    }
    const Eigen::MatrixXd& TriMesh::getFaceNormals() const {
        
        return m_face_normals;
    }
    void TriMesh::computeFaceNormals() {
        const int num_faces = m_faces.rows();
        m_face_normals.resize(num_faces, 3);
        
        for (int i = 0; i < num_faces; ++i) {
            const int idx0 = m_faces(i, 0);
            const int idx1 = m_faces(i, 1);
            const int idx2 = m_faces(i, 2);
            
            if (idx0 >= m_vertices.rows() || idx1 >= m_vertices.rows() || idx2 >= m_vertices.rows()) {
                throw std::runtime_error("Invalid vertex index in triangle");
            }
            
            const Eigen::Vector3d v0 = m_vertices.row(idx0);
            const Eigen::Vector3d v1 = m_vertices.row(idx1);
            const Eigen::Vector3d v2 = m_vertices.row(idx2);
            
            const Eigen::Vector3d edge1 = v1 - v0;
            const Eigen::Vector3d edge2 = v2 - v0;
            
            Eigen::Vector3d normal = edge1.cross(edge2);
            const double norm = normal.norm();
            
            if (norm > 1e-8) {
                normal /= norm;
            } else {
                normal = Eigen::Vector3d(0, 0, 1); 
            }
            
            m_face_normals.row(i) = normal;
        }
    }
}