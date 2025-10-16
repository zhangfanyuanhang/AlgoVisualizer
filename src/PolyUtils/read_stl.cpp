#include "PolyUtils/read_stl.h"
#include <igl/readSTL.h>
#include <iostream>
#include <filesystem>
#include <Eigen/Core>
#include <Eigen/Dense>
#include <memory>

#include "PolyAM/AMPrinter.h"
#include "PolyCore/poly_core.h"
#include "PolyCore/tri_mesh.h"
#include "PolyAM/AMmesh.h"
#include "PolyAm/AMentity.h"



namespace polyutils {

bool ReadSTL::read(const std::string& filePath) {
    
    if (!filePath.empty()) { 
        FILE* file = nullptr; ;
        fopen_s(&file,filePath.c_str(), "rb");
        std::filesystem::path path(filePath);
        std::string fileName = path.stem().string();
        Eigen::MatrixXd vertex;
        Eigen::MatrixXi triangle;
        Eigen::MatrixXd normal;
        if (igl::readSTL(file, vertex, triangle,normal)) {
            std::unique_ptr<polycore::PolyMesh> mesh = std::make_unique<polycore::TriMesh>(fileName,vertex, triangle);
            std::unique_ptr<polyam::AMEntity> entity = std::make_unique<polyam::AMMesh>(mesh->getName(),std::move(mesh));
//          polycore::g_printer->addMesh(fileName, mesh);
            polyam::g_printer->addEntity(entity, fileName, nullptr);
            std::cout << "Mesh loaded successfully!" << std::endl;
        } else {
            std::cerr << "Failed to load mesh from: " << filePath << std::endl;
        }
    }
    return true;
}

}

