
#include "PolyUtils/file_dialog.h"
#include <iostream>

namespace polyutils {
    std::string FileDialog::openFileDialog(const std::string& filter) {
    OPENFILENAME ofn;
    char szFile[260] = {0}; 
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = filter.c_str();
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

    // 设置默认路径为当前工作区路径
    std::string currentPath = std::filesystem::current_path().string();
    ofn.lpstrInitialDir = currentPath.c_str();

    if (GetOpenFileName(&ofn)) {
        return ofn.lpstrFile;
    }
    return "";
}

}