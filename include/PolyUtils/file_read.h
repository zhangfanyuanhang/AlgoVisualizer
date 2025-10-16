# pragma once

#ifndef POLY_UTILS_FILE_READ_H
#define POLY_UTILS_FILE_READ_H  

#include <string>
#include <memory>

namespace polyutils {

   class FileRead {
   public:  
        virtual ~FileRead() = default;
        // 读取文件接口
        virtual bool read(const std::string& filename) = 0;

        // 工厂方法，根据文件扩展名创建对应的读取器
        static std::unique_ptr<FileRead> create(const std::string& filename);
   };

}  // namespace polyutils

#endif // POLY_UTILS_FILE_READ_H