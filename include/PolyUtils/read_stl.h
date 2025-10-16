#pragma once

#ifndef POLY_UTILS_READ_STL_H
#define POLY_UTILS_READ_STL_H

#include "file_read.h"
#include <string>
#include <Eigen/Core>

namespace polyutils {

    class ReadSTL : public FileRead {
    public:
        ReadSTL() = default;
        ~ReadSTL() override = default;

        bool read(const std::string& filename) override;

        // 顶点和面数据
        Eigen::MatrixXd V;
        Eigen::MatrixXi F;
    };
}

#endif // POLY_UTILS_READ_STL_H
