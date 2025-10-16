cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(PolyAM)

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
    AMPrinter.cpp
    AMTree.cpp
    AMEntity.cpp
    AMVolume.cpp
    AMLayer.cpp
    AMLayerSlicer.cpp
    AMPlaneSlicer.cpp
    AMMesh.cpp
    AMRegion.cpp
    AMRoute.cpp
    AMUtils.cpp
    AMSurfaceOffset.cpp
    LatticeRegion.cpp
    MeshRegion.cpp
    PolyRegion.cpp
    PolyRoute.cpp

    AMSkeleton2d.cpp
    AMDecomposition2d.cpp
    AMSurfaceSlicer.cpp
)

# 添加静态库
add_library(PolyAM STATIC ${SOURCES})

# 如果需要链接其他库，可以在这里添加
# target_link_libraries(PolyCore <library_name>)