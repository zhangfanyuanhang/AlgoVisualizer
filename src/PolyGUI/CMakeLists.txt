cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(PolyGUI)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 包含头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/polyscope/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/polyscope/include/imgui)
include_directories(${CMAKE_SOURCE_DIR}/packages/libigl/include)


# 定义源文件列表
set(SOURCES
    poly_gui.cpp
    menu_bar.cpp
    mouse_event.cpp
    log_gui.cpp
    tree_view.cpp
    AMEntityGui.cpp
    AMVolumeGui.cpp
    AMMeshGui.cpp
    AMLayerGui.cpp
    AMRegionGui.cpp
    AMRouteGui.cpp
    algo_gui.cpp
    AMSurfaceOffsetGui.cpp
    AMPlaneSlicerGui.cpp
    AMSkeleton2DGui.cpp
    AMDecomposition2dGui.cpp
    AMSurfaceSlicerGui.cpp
    
)

# 添加静态库
add_library(PolyGUI STATIC ${SOURCES})



