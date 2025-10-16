#include "PolyUtils/file_read.h"
#include "PolyUtils/read_ply.h"
#include "PolyUtils/read_stl.h"
#include <algorithm>

namespace polyutils {

std::unique_ptr<FileRead> FileRead::create(const std::string& filename) {
    auto ext_pos = filename.find_last_of('.');
    if (ext_pos == std::string::npos) return nullptr;
    std::string ext = filename.substr(ext_pos + 1);
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    if (ext == "ply") {
        return std::make_unique<ReadPLY>();
    } else if (ext == "stl") {
        return std::make_unique<ReadSTL>();
    }
    return nullptr;
}

} // namespace polyutils
