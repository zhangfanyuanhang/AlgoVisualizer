# pragma once

#ifndef POLY_UTILS_READ_PLY_H
#define POLY_UTILS_READ_PLY_H

#include "file_read.h"
#include <string>

namespace polyutils { 

    class ReadPLY : public FileRead {
    public:
        ReadPLY() = default;
        ~ReadPLY() override = default;

        bool read(const std::string& filename) override;
        // 可根据需要添加PLY数据结构成员
    };
}

#endif // POLY_UTILS_READ_PLY_H
