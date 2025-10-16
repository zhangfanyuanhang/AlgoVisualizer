#include "PolyCore/poly_mesh.h"  
#include <igl/boundary_loop.h>
#include <igl/boundary_facets.h>
#include <igl/edge_topology.h>

#include <polyscope/surface_mesh.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
// Implementations of SurfaceMesh functions

namespace polycore { 

    /**
     * @brief Convert GLM 4x4 matrix to Eigen 4x4 matrix
     * @param glmMatrix The GLM matrix to convert
     * @return The corresponding Eigen matrix
     */
    Eigen::Matrix4d glmToEigen(const glm::mat4& glmMatrix) {
        Eigen::Matrix4d eigenMatrix;
        const float* data = glm::value_ptr(glmMatrix);
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                eigenMatrix(i, j) = static_cast<double>(data[i * 4 + j]);
            }
        }
        return eigenMatrix;
    }

     PolyMesh::PolyMesh(const std::string& name,const Eigen::MatrixXd& V, const Eigen::MatrixXi& F)
     :PolyGeom(name),  m_vertices(V), m_faces(F) {
 
     }
   
     void PolyMesh::registerGeom(const std::string& name) {
         m_name = name;
         m_structure = polyscope::registerSurfaceMesh(m_name, m_vertices, m_faces);
     }
     void PolyMesh::updateVertices()
     {
        if (m_structure == nullptr) {
            return;
        }
        
        // Get the transformation matrix from polyscope
        glm::mat4 glmTransform = m_structure->getTransform();
        Eigen::Matrix4d eigenTransform = glmToEigen(glmTransform);
        
        // Store original vertices if not already stored
        if (m_original_vertices.rows() == 0) {
            m_original_vertices = m_vertices;
        }
        
        // Apply transformation to vertices
        // Convert vertices to homogeneous coordinates
        Eigen::MatrixXd homogeneousVertices = m_original_vertices;
        Eigen::MatrixXd ones = Eigen::MatrixXd::Ones(homogeneousVertices.rows(), 1);
        homogeneousVertices.conservativeResize(homogeneousVertices.rows(), 4);
        homogeneousVertices.col(3) = ones;
        
        // Apply transformation: V' = V * T^T (since Eigen stores vertices as rows)
        Eigen::MatrixXd transformedVertices = homogeneousVertices * eigenTransform.transpose();
        
        // Extract 3D coordinates (remove homogeneous coordinate)
        m_vertices = transformedVertices.leftCols(3);
        
        // Update the polyscope structure with new vertices
        // if (auto* surfaceMesh = dynamic_cast<polyscope::SurfaceMesh*>(m_structure)) {
        //     surfaceMesh->updateVertexPositions(m_vertices);
        // }
     }
    const Eigen::MatrixXd& PolyMesh::getVertices() const
    {
        return m_vertices;
    }
    const Eigen::MatrixXi& PolyMesh::getFaces() const
    {
        return m_faces;
    }
    const Eigen::MatrixXd& PolyMesh::getFaceNormals() const
    {
        return m_face_normals;
    }

    const std::string& PolyMesh::getName() const
    {
        return m_name;
    }

    void PolyMesh::setEnabled(bool enable)
    {
        PolyGeom::setEnabled(enable);
    }
    bool PolyMesh::isEnabled()
    {
        return PolyGeom::isEnabled();
    }
    
    std::vector<Polyline3D> PolyMesh::getBoundaryPolylines() const
    {
        // Use igl::boundary_facets to get boundary edges
        Eigen::MatrixXi boundaryEdges;
        igl::boundary_facets(m_faces, boundaryEdges);
        
        std::vector<Polyline3D> polylines;
        
        if (boundaryEdges.rows() == 0) {
            return polylines; // No boundary edges
        }
        
        // Group boundary edges into polylines
        std::vector<std::vector<Point3d>> polylineVertices;
        std::vector<bool> visited(boundaryEdges.rows(), false);
        
        for (int i = 0; i < boundaryEdges.rows(); ++i) {
            if (visited[i]) continue;
            
            // Start a new polyline
            std::vector<Point3d> vertices;
            
            // Add the first edge
            int v1 = boundaryEdges(i, 0);
            int v2 = boundaryEdges(i, 1);
            Point3d p1(m_vertices(v1, 0), m_vertices(v1, 1), m_vertices(v1, 2));
            Point3d p2(m_vertices(v2, 0), m_vertices(v2, 1), m_vertices(v2, 2));
            vertices.push_back(p1);
            vertices.push_back(p2);
            visited[i] = true;
            
            // Try to extend the polyline in both directions
            bool foundNext = true;
            while (foundNext) {
                foundNext = false;
                for (int j = 0; j < boundaryEdges.rows(); ++j) {
                    if (visited[j]) continue;
                    
                    int nextV1 = boundaryEdges(j, 0);
                    int nextV2 = boundaryEdges(j, 1);
                    
                    // Check if this edge connects to the end of our polyline
                    if (nextV1 == v2) {
                        Point3d p(m_vertices(nextV2, 0), m_vertices(nextV2, 1), m_vertices(nextV2, 2));
                        vertices.push_back(p);
                        v2 = nextV2;
                        visited[j] = true;
                        foundNext = true;
                        break;
                    } else if (nextV2 == v2) {
                        Point3d p(m_vertices(nextV1, 0), m_vertices(nextV1, 1), m_vertices(nextV1, 2));
                        vertices.push_back(p);
                        v2 = nextV1;
                        visited[j] = true;
                        foundNext = true;
                        break;
                    }
                }
            }
            
            polylineVertices.push_back(vertices);
        }
        
        // Convert to Polyline3D objects
        for (size_t i = 0; i < polylineVertices.size(); ++i) {
            std::string polylineName = m_name + "_boundary_" + std::to_string(i);
            Polyline3D polyline(polylineName, polylineVertices[i]);
            polylines.push_back(polyline);
        }
        
        return polylines;
    }
    
    std::vector<Polyline3D> PolyMesh::getBoundaryPolylines(double interval) const
    {
        // Use igl::boundary_facets to get boundary edges
        Eigen::MatrixXi boundaryEdges;
        igl::boundary_facets(m_faces, boundaryEdges);
        
        std::vector<Polyline3D> polylines;
        
        if (boundaryEdges.rows() == 0) {
            return polylines; // No boundary edges
        }
        
        // Group boundary edges into polylines
        std::vector<std::vector<Point3d>> polylineVertices;
        std::vector<bool> visited(boundaryEdges.rows(), false);
        
        for (int i = 0; i < boundaryEdges.rows(); ++i) {
            if (visited[i]) continue;
            
            // Start a new polyline
            std::vector<Point3d> vertices;
            
            // Add the first edge
            int v1 = boundaryEdges(i, 0);
            int v2 = boundaryEdges(i, 1);
            Point3d p1(m_vertices(v1, 0), m_vertices(v1, 1), m_vertices(v1, 2));
            Point3d p2(m_vertices(v2, 0), m_vertices(v2, 1), m_vertices(v2, 2));
            vertices.push_back(p1);
            vertices.push_back(p2);
            visited[i] = true;
            
            // Try to extend the polyline in both directions
            bool foundNext = true;
            while (foundNext) {
                foundNext = false;
                for (int j = 0; j < boundaryEdges.rows(); ++j) {
                    if (visited[j]) continue;
                    
                    int nextV1 = boundaryEdges(j, 0);
                    int nextV2 = boundaryEdges(j, 1);
                    
                    // Check if this edge connects to the end of our polyline
                    if (nextV1 == v2) {
                        Point3d p(m_vertices(nextV2, 0), m_vertices(nextV2, 1), m_vertices(nextV2, 2));
                        vertices.push_back(p);
                        v2 = nextV2;
                        visited[j] = true;
                        foundNext = true;
                        break;
                    } else if (nextV2 == v2) {
                        Point3d p(m_vertices(nextV1, 0), m_vertices(nextV1, 1), m_vertices(nextV1, 2));
                        vertices.push_back(p);
                        v2 = nextV1;
                        visited[j] = true;
                        foundNext = true;
                        break;
                    }
                }
            }
            
            polylineVertices.push_back(vertices);
        }
        
        // Convert to Polyline3D objects
        for (size_t i = 0; i < polylineVertices.size(); ++i) {
            std::string polylineName = m_name + "_boundary_" + std::to_string(i);
            Polyline3D polyline(polylineName, polylineVertices[i]);
            Polyline sampledPolyline = polyline.sampleAtEqualIntervals(interval);
            Polyline3D sampledPolyline3D(sampledPolyline);
            polylines.push_back(sampledPolyline3D);
        }

        return  polylines;
    }

    bool PolyMesh::isClosed() const
    {
        // Use igl::boundary_facets to check if mesh is closed
        Eigen::MatrixXi boundaryEdges;
        igl::boundary_facets(m_faces, boundaryEdges);
        if (boundaryEdges.rows() > 0) {
            return false;
        }

        Eigen::MatrixXi EV;
        Eigen::MatrixXi FE;
        Eigen::MatrixXi EF;
        igl::edge_topology(m_vertices,m_faces, EV, FE, EF);

        for (int i = 0; i < EV.rows(); ++i) {
            if (EF(i, 1) != 1) {
                return false;
            }
        }
        return true;
    }
    
}