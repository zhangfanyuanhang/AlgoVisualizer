#pragma once
#ifndef PLANE_SLICER_H
#define PLANE_SLICER_H

#include "layer_slicer.h"
#include <Eigen/Geometry>
#include <Eigen/Dense>
#include "PolyCore/poly_plane.h"
#include "PolyCore/tri_mesh.h"
#include "slice_param.h"
#include "slice_data.h"
#include <unordered_map>
#include <vector>
#include <functional>  // 添加 std::hash 支持
#include <map>
#include <variant>


  

namespace polyalgo {

    // 派生类 PlaneSlicer
    class PlaneSlicer : public LayerSlicer {
    private:
       struct Point64t {
            int64_t x, y, z;
            Point64t(int64_t x, int64_t y, int64_t z) : x(x), y(y), z(z) {}
            bool operator<(const Point64t& other) const {
                return std::tie(x, y, z) < std::tie(other.x, other.y, other.z);
            }
            bool operator==(const Point64t& other) const {
                return x == other.x && y == other.y && z == other.z;
            }
        };

        // 添加自定义哈希函数结构体
        struct Point64tHash {
            size_t operator()(const Point64t& p) const {
                // 使用黄金比例常数减少哈希冲突
                constexpr size_t kPrime = 0x9e3779b9;
                size_t seed = 0;
                seed ^= std::hash<int64_t>{}(p.x) + kPrime + (seed << 6) + (seed >> 2);
                seed ^= std::hash<int64_t>{}(p.y) + kPrime + (seed << 6) + (seed >> 2);
                seed ^= std::hash<int64_t>{}(p.z) + kPrime + (seed << 6) + (seed >> 2);
                return seed;
            }
        };
    public:
        //PlaneSlicer(const polycore::TriMesh* mesh) ;
        ~PlaneSlicer() override;
        PlaneSlicer(const void* mesh);
        void slice(const std::unique_ptr<SliceParam>& param,std::unique_ptr<SliceData>& slice_data) override;
        void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) override;
        void setData(const void* mesh)  override;
    private:
        const polycore::TriMesh* m_mesh;
        const PlaneSliceParam* m_slice_param;
    private:
        bool isTriangleCoplanar(double d0, double d1, double d2);
        bool isTriangleNoIntersection(double d0, double d1, double d2);
        void addTriangleEdgesToContour(int f0, int f1, int f2,const Eigen::MatrixX3d& vertices, const polycore::Vector3d& faceNormal);
        void addLineSegmentToContour(const polycore::Vector3d& p1, const polycore::Vector3d& p2, const polycore::Vector3d& faceNormal);
        size_t addPointWithIndex(const polycore::Vector3d& point);
        void addEdgesToContour(std::vector<std::list<size_t>>& contour_edge_indices);
        void addPointsFrame(const std::vector<std::list<size_t>>& contour_edge_indices,std::vector<polycore::Point3d>& points_direction);
        void clear();
    private:
        // 修改 unordered_map 声明，显式指定自定义哈希类型
        std::unordered_map<Point64t, size_t, Point64tHash> m_point_to_index;  
    //  std::vector<polycore::Point3d> m_contour_points; 
       std::vector<std::pair<size_t,size_t>> m_edges; 
       std::map<size_t,polycore::Vector3d> m_edge_normals;
    };

}
#endif // PLANE_SLICER_H