cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(PolyUtils)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 包含头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/libigl/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/polyscope/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/polyscope/include/imgui)
# 定义源文件列表
set(SOURCES
    file_dialog.cpp
    file_read.cpp
    read_ply.cpp
    read_stl.cpp
    poly_utils.cpp
)

# 添加静态库
add_library(PolyUtils STATIC ${SOURCES})

# 如果需要链接其他库，可以在这里添加
# target_link_libraries(PolyCore <library_name>)
