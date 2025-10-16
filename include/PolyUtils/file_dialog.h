#ifndef PolyUtils_FILE_DIALOG_H
#define PolyUtils_FILE_DIALOG_H

#include <string>
#include <windows.h>
#include <filesystem>

namespace polyutils {
    class FileDialog {
    public:
        static std::string openFileDialog(const std::string& filter = "PLY/STL Model\0*.ply;*.stl\0");
        static std::string saveFileDialog(const std::string& filter = "PLY/STL Model\0*.ply;*.stl\0");
    };
}

#endif