cmake_minimum_required(VERSION 3.15)

# 设置项目名称
project(AlgoVisualizer)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_definitions(-DNOMINMAX)
add_definitions(-DGLM_ENABLE_EXPERIMENTAL)
add_definitions(-DIGL_STATIC_LIBRARY)
add_definitions(-IMATH_HALF_NO_LOOKUP_TABLE)
# 包含头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/boost_1_88_0/include)
# 添加 libigl 的头文件路径
include_directories(${CMAKE_SOURCE_DIR}/packages/libigl/include)
# 添加 Eigen 的头文件路径
include_directories(${CMAKE_SOURCE_DIR}/packages/eigen3)


# 添加 glfw 的头文件路径
include_directories(${CMAKE_SOURCE_DIR}/packages/polyscope/include)
include_directories(${CMAKE_SOURCE_DIR}/packages/polyscope/include/imgui)

add_subdirectory(${CMAKE_SOURCE_DIR}/src/PolyAlgo)
add_subdirectory(${CMAKE_SOURCE_DIR}/src/PolyUtils)
add_subdirectory(${CMAKE_SOURCE_DIR}/src/PolyGUI)
add_subdirectory(${CMAKE_SOURCE_DIR}/src/PolyCore)
add_subdirectory(${CMAKE_SOURCE_DIR}/src/PolyAM)


# 添加 openvdb 的库文件路径
include_directories(${CMAKE_SOURCE_DIR}/openvdb/include)
# 2. 设置链接目录（多配置处理）

# 主程序源文件
set(MAIN_SOURCES
    src/main.cpp
)

# 添加可执行文件
add_executable(AlgoVisualizer ${MAIN_SOURCES} ${GLAD_SOURCES})

# 根据构建类型设置 libigl 的库目录
# 这样可以自动切换 debug/release
# 需要 CMake 3.13 及以上

target_link_directories(AlgoVisualizer
    PRIVATE

    $<$<CONFIG:Release>:${CMAKE_SOURCE_DIR}/packages/polyscope/lib/Release>
    # $<$<CONFIG:Release>:${CMAKE_SOURCE_DIR}/packages/imgui/lib/Release>
    $<$<CONFIG:Release>:${CMAKE_SOURCE_DIR}/packages/libigl/lib/release>
    $<$<CONFIG:Release>:${CMAKE_SOURCE_DIR}/build/src/PolyCore/Release>
    $<$<CONFIG:Release>:${CMAKE_SOURCE_DIR}/build/src/PolyGUI/Release>
    $<$<CONFIG:Release>:${CMAKE_SOURCE_DIR}/build/src/PolyUtils/Release>
    # $<$<CONFIG:Release>:${CMAKE_SOURCE_DIR}/packages/glfw/lib/Release>
    $<$<CONFIG:Release>:${CMAKE_SOURCE_DIR}/packages/openvdb/lib/Release>
    $<$<CONFIG:Release>:${CMAKE_SOURCE_DIR}/packages/geogram/lib/Release>
    $<$<CONFIG:Release>:${CMAKE_SOURCE_DIR}/packages/mpfr/lib/Release>
    $<$<CONFIG:Release>:${CMAKE_SOURCE_DIR}/packages/gmp/lib/Release>
    $<$<CONFIG:Release>:${CMAKE_SOURCE_DIR}/packages/gmp/glad/Release>

    # $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/packages/imgui/lib/Debug>
    $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/packages/polyscope/lib/Debug>
    $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/packages/libigl/lib/debug>
    $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/build/src/PolyCore/Debug>
    $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/build/src/PolyGUI/Debug>
    $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/build/src/PolyUtils/Debug>
    # $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/packages/glfw/lib/Debug>

    $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/packages/openvdb/lib/Debug>
    $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/packages/geogram/lib/Debug>
    $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/packages/mpfr/lib/Debug>
    $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/packages/gmp/lib/Debug>
    $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/packages/glad/lib/Debug>
)

# 如果需要链接其他库，可以在这里添加
target_link_libraries(AlgoVisualizer PolyAlgo PolyUtils PolyGUI PolyCore PolyAM)
target_link_libraries(AlgoVisualizer polyscope imgui glfw igl stb glad)
target_link_libraries(AlgoVisualizer openvdb geogram)
target_link_libraries(AlgoVisualizer mpfr gmpxx gmp)
# 为特定目标添加 /bigobj 选项
if (MSVC)
    target_compile_options(PolyAlgo PRIVATE /bigobj)
endif()

