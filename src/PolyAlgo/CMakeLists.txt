cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(PolyAlgo)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
add_definitions(-IMATH_HALF_NO_LOOKUP_TABLE)
# 包含头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/boost_1_88_0/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/libigl/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/polyscope/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/polyscope/include/imgui)
include_directories(${CMAKE_SOURCE_DIR}/packages/openvdb/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/geogram/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/CGAL/include)
# 定义源文件列表
set(SOURCES
    geom_algo.cpp
    layer_slicer.cpp
    plane_slicer.cpp
    poly_algo.cpp
    surface_offset.cpp

    slice_data.cpp
    offset_data.cpp
   
    skeleton2d.cpp
    particle_list.cpp
    skeleton_data.cpp

    decomposition2d.cpp
    decomposition_data.cpp
    surface_slicer.cpp


)

# 添加静态库
add_library(PolyAlgo STATIC ${SOURCES})

# 如果需要链接其他库，可以在这里添加
# target_link_libraries(PolyCore <library_name>)
