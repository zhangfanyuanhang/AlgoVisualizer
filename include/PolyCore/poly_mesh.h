#ifndef POLY_MESH_H
#define POLY_MESH_H

#include <string>
#include <Eigen/Dense>
#include <Eigen/Core>
#include "poly_geom.h"
#include "poly_line3d.h"
#include <vector>

namespace polycore {
    class PolyMesh :public PolyGeom {
    protected:
        PolyMesh(const std::string& name,const Eigen::MatrixXd& V, const Eigen::MatrixXi& F);
    public:
        virtual ~PolyMesh() = default;
        
        // Properties and methods for surface mesh
        virtual const std::string& getName() const;
        virtual const Eigen::MatrixXd& getVertices() const;
        virtual const Eigen::MatrixXi& getFaces() const;
        virtual const Eigen::MatrixXd& getFaceNormals() const;
        virtual bool isClosed() const;

       
        /**
         * @brief Extract boundary polylines from the mesh
         * @return A vector of 3D polylines representing the boundaries
         */
        virtual std::vector<Polyline3D> getBoundaryPolylines() const;
        
        /**
         * @brief Extract boundary polylines from the mesh and sample them at equal intervals
         * @param interval The distance between sample points
         * @return A vector of 3D polylines representing the sampled boundaries
         */
        virtual std::vector<Polyline3D> getBoundaryPolylines(double interval) const;

        void setEnabled(bool enable)override;
        bool isEnabled() override;
        virtual void registerGeom(const std::string& name) override;
        virtual void updateVertices() override;
    protected:
        Eigen::MatrixXd m_vertices; // Vertex positions
        Eigen::MatrixXi m_faces;    // Face indices
        Eigen::MatrixXd m_face_normals; // Face normals
        Eigen::MatrixXd m_original_vertices; // Original vertex positions before transformation
    
    };
}  // namespace polycore

#endif // POLY_MESH_H