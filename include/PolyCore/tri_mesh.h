#ifndef TRI_MESH_H
#define TRI_MESH_H

#include "poly_mesh.h"
#include <vector>
#include <Eigen/Dense>
#include <Eigen/Core>

namespace polycore {
    class TriMesh : public PolyMesh {
    public:
        TriMesh(const std::string& name,const Eigen::MatrixXd& V, const Eigen::MatrixXi& F);

        virtual const Eigen::MatrixXd& getFaceNormals() const override;
        
        virtual ~TriMesh() = default;
    protected:
            void computeFaceNormals();
    private:
        
    };
}  // namespace polycore

#endif // TRI_MESH_H