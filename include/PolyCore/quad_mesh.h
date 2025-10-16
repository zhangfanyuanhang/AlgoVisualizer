#pragma once

#ifndef POLYCORE_QUAD_MESH_H
#define POLYCORE_QUAD_MESH_H


#include "poly_mesh.h"
#include <vector>
#include <Eigen/Dense>
#include <Eigen/Core>

namespace polycore {
    class QuadMesh : public PolyMesh {
    public:
        QuadMesh(const std::string& name,const Eigen::MatrixXd& V, const Eigen::MatrixXi& F);

        
         virtual const Eigen::MatrixXd& getFaceNormals() const override;
     
       
    protected:
            void computeFaceNormals();
    private:
        
    };
}  // namespace polycore



#endif // POLYCORE_QUAD_MESH_H