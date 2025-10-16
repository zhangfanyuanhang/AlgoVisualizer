#include "PolyUtils/read_ply.h"
#include <fstream>
#include <iostream>
#include <igl/readPLY.h>
#include <filesystem>
#include <memory>

#include "PolyAM/AMPrinter.h"
#include "PolyCore/poly_core.h"
#include "PolyCore/tri_mesh.h"
#include "PolyAM/AMmesh.h"
#include "PolyAM/AMentity.h"




namespace polyutils {

bool ReadPLY::read(const std::string& filePath) {

    if (!filePath.empty()) { 
        std::filesystem::path path(filePath);
        std::string fileName = path.stem().string();
        Eigen::MatrixXd vertex;
        Eigen::MatrixXi triangle;
        if (igl::readPLY(filePath, vertex, triangle)) {
            std::unique_ptr<polycore::PolyMesh> mesh = std::make_unique<polycore::TriMesh>(fileName,vertex, triangle);
            std::unique_ptr<polyam::AMEntity> entity = std::make_unique<polyam::AMMesh>(mesh->getName(),std::move(mesh));
            polyam::g_printer->addEntity(entity, fileName, nullptr);
            std::cout << "Mesh loaded successfully!" << std::endl;
        } else {
            std::cerr << "Failed to load mesh from: " << filePath << std::endl;
        }
    }
    return true;
}

}
