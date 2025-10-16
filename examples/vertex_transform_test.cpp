#include "PolyCore/poly_mesh.h"
#include <iostream>
#include <Eigen/Dense>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

using namespace polycore;

int main() {
    // Create a simple triangle mesh
    Eigen::MatrixXd vertices(3, 3);
    vertices << 0.0, 0.0, 0.0,
                1.0, 0.0, 0.0,
                0.5, 1.0, 0.0;
    
    Eigen::MatrixXi faces(1, 3);
    faces << 0, 1, 2;
    
    // Create mesh
    PolyMesh mesh("test_mesh", vertices, faces);
    mesh.registerGeom("test_mesh");
    
    std::cout << "Original vertices:" << std::endl;
    std::cout << mesh.getVertices() << std::endl;
    
    // Apply transformation (this would normally be done through polyscope UI)
    // For demonstration, we'll manually set a transform
    auto* structure = const_cast<polyscope::Structure*>(mesh.m_structure);
    if (structure) {
        // Create a translation matrix
        glm::mat4 transform = glm::mat4(1.0f);
        transform[3][0] = 2.0f; // Translate in X by 2
        transform[3][1] = 1.0f; // Translate in Y by 1
        transform[3][2] = 0.5f; // Translate in Z by 0.5
        
        structure->setTransform(transform);
        
        // Update vertices with the transformation
        mesh.updateVertices();
        
        std::cout << "\nTransformed vertices:" << std::endl;
        std::cout << mesh.getVertices() << std::endl;
    }
    
    return 0;
}
