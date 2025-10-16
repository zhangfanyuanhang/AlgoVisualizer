cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(PolyCore)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 包含头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/boost_1_88_0/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/libigl/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/polyscope/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/polyscope/include/imgui)
include_directories(${CMAKE_SOURCE_DIR}/packages/openvdb/include)

# 定义源文件列表
set(SOURCES
    tri_mesh.cpp
    quad_mesh.cpp
    poly_mesh.cpp
    poly_gon.cpp
    poly_gon2d.cpp
    poly_gon3d.cpp
    elem_lattice.cpp
    voxel_lattice.cpp
    pixel_lattice.cpp
    poly_line.cpp
    poly_line2d.cpp
    poly_line3d.cpp
    tree_graph.cpp
    poly_core.cpp
    poly_plane.cpp
    poly_geom.cpp
)

# 添加静态库
add_library(PolyCore STATIC ${SOURCES})

# 如果需要链接其他库，可以在这里添加
# target_link_libraries(PolyCore <library_name>)