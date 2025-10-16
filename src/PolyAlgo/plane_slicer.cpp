#include "PolyAlgo/plane_slicer.h"
#include "PolyCore/poly_core.h"
#include <iostream>
#include <unordered_map>
#include <tuple>
#include <cmath>
#include <algorithm>
#include "PolyGUI/poly_gui.h"

namespace polyalgo {

    
    PlaneSlicer::~PlaneSlicer() {

    }
    // PlaneSlicer::PlaneSlicer(const polycore::TriMesh* mesh):
    //     m_mesh(mesh)
    // {
       
    // }
    PlaneSlicer::PlaneSlicer(const void* mesh):LayerSlicer(mesh)
    {
        m_mesh = nullptr;
        if(nullptr != mesh ){
             m_mesh = static_cast<const polycore::TriMesh*>(mesh);
        }
    }
    void PlaneSlicer::clear()
    {
        m_point_to_index.clear();
        m_contour_points.clear();
        m_contour_edges.clear();
        m_points_direction.clear();
        m_edges.clear();
        m_edge_normals.clear();
    }
    void PlaneSlicer::setData(const void* mesh)
    {
        if(nullptr != mesh ){
             m_mesh = static_cast<const polycore::TriMesh*>(mesh);
        }
    }
    void PlaneSlicer::execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) 
     {
         polygui::g_logger->addLog("Error: Invalid parameters or data in PlaneSlicer execute.\n");
     }

    void PlaneSlicer::slice(const std::unique_ptr<SliceParam>& param,std::unique_ptr<SliceData>& slice_data){
       
        // 参数类型检查和转换
        m_slice_param = dynamic_cast<const PlaneSliceParam*>(param.get());
    
        const polycore::PolyPlane& plane = m_slice_param->getPlane();
        const auto& vertices = m_mesh->getVertices();
        const auto& triangles = m_mesh->getFaces();
        const auto& normals = m_mesh->getFaceNormals();
        for (int i = 0; i < triangles.rows(); ++i) {
            polycore::Vector3i face = triangles.row(i);
            polycore::Vector3d v0 = vertices.row(face[0]);
            polycore::Vector3d v1 = vertices.row(face[1]);
            polycore::Vector3d v2 = vertices.row(face[2]);

            // 计算顶点到平面的距离
            double d0 = plane.distanceToPoint(v0);
            double d1 = plane.distanceToPoint(v1);
            double d2 = plane.distanceToPoint(v2);

            // 判断三角形与平面关系
            if (isTriangleCoplanar(d0, d1, d2)) {
                // 共面情况：添加整个三角形的边到轮廓线
                addTriangleEdgesToContour(face[0], face[1], face[2], vertices,normals.row(i));
            } 
            else if (isTriangleNoIntersection(d0, d1, d2)) {
                // 不相交情况：直接跳过
                continue;
            }
            else {
                std::vector<polycore::Vector3d> intersections;
                // 检查每条边 (0-1), (1-2), (2-0)
                for (int j = 0; j < 3; ++j) {
                    int idx1 = face[j];
                    int idx2 = face[(j+1)%3];
                    polycore::Vector3d v1 = vertices.row(idx1);
                    polycore::Vector3d v2 = vertices.row(idx2);
                    double dj = plane.distanceToPoint(v1);
                    double dk = plane.distanceToPoint(v2);
                    // 判断边是否与平面相交
                    if (dj * dk < -1e-12) {  // 符号不同
                        // 计算交点（线性插值）
                        double t = dj / (dj - dk);
                        polycore::Vector3d intersection = v1 + t*(v2 - v1);
                        intersections.push_back(intersection);
                    }
                   // 处理点在平面上的情况
                    else{
                         if (std::abs(dj) < 1e-6) {
                            intersections.push_back(v1);
                        }
                         if (std::abs(dk) < 1e-6) {
                            intersections.push_back(v2);
                        }
                    }
                }
                
                if (intersections.size() >= 2) {
                    // 添加线段到轮廓线
                    addLineSegmentToContour(intersections[0], intersections[intersections.size()-1],normals.row(i));

                } else if (intersections.size() == 1) {
                    addLineSegmentToContour(intersections[0], intersections[0],normals.row(i));
                }else{
                    polygui::g_logger->addLog("Warning: No Found intersection %d.\n",intersections.size());
                }
            }
        }
        if(m_contour_points.empty()) {
            polygui::g_logger->addLog("No intersection found with the plane.\n");
            return;
        }

        std::vector<std::list<size_t>> contour_edge_indices;
        addEdgesToContour(contour_edge_indices);
        size_t contour_size = contour_edge_indices.size();
        if(contour_size){
            m_contour_edges.resize(contour_size);
            for(size_t i = 0; i < contour_size; ++i) {
                for(auto edge_index : contour_edge_indices[i]) {
                    m_contour_edges[i].emplace_back(m_edges[edge_index]);
                }
            }
        } else {
            m_contour_edges.clear();
        }

        addPointsFrame(contour_edge_indices,m_points_direction);

        if(!m_contour_points.empty() ){
            auto cur_slice_data = std::make_unique<PlaneSliceData>(m_slice_param->getPlane());
            spliteContourWithPlane(cur_slice_data->m_new_contours);
            slice_data = std::move(cur_slice_data);
            
        }
        clear();
    }
    bool PlaneSlicer::isTriangleCoplanar(double d0, double d1, double d2) {
        return std::abs(d0) < polycore::EPSILON && 
               std::abs(d1) < polycore::EPSILON && 
               std::abs(d2) < polycore::EPSILON;
    }

    bool PlaneSlicer::isTriangleNoIntersection(double d0, double d1, double d2) {
        return (d0 > 0 && d1 > 0 && d2 > 0) || (d0 < 0 && d1 < 0 && d2 < 0);
    }

    size_t PlaneSlicer::addPointWithIndex(const polycore::Vector3d& point) {
        Point64t key(
            (int64_t)std::round(point.x() / polycore::EPSILON),
            (int64_t)std::round(point.y() / polycore::EPSILON),
            (int64_t)std::round(point.z() / polycore::EPSILON)
        );
        auto it = m_point_to_index.find(key);
        if (it != m_point_to_index.end()) {
            return it->second; 
        }
        size_t new_index = m_contour_points.size();
        m_contour_points.push_back(point);
        m_point_to_index[key] = new_index;
        return new_index;

    }

    void PlaneSlicer::addTriangleEdgesToContour(int f0, int f1, int f2, 
                                              const Eigen::MatrixX3d& vertices,const polycore::Vector3d& faceNormal) {
      
        size_t idx0 = addPointWithIndex(vertices.row(f0));
        size_t idx1 = addPointWithIndex(vertices.row(f1));
        size_t idx2 = addPointWithIndex(vertices.row(f2));
        
        m_edge_normals[m_edges.size()] =faceNormal;
        m_edges.emplace_back(idx0, idx1);
        m_edge_normals[m_edges.size()] =faceNormal;
        m_edges.emplace_back(idx1, idx2);
        m_edge_normals[m_edges.size()] =faceNormal;
        m_edges.emplace_back(idx2, idx0);

    }

    void PlaneSlicer::addLineSegmentToContour(const polycore::Vector3d& p1, const polycore::Vector3d& p2,const polycore::Vector3d& faceNormal) {
       
        size_t idx1 = addPointWithIndex(p1);
        size_t idx2 = addPointWithIndex(p2);
    
        m_edge_normals[m_edges.size()] =faceNormal;
        m_edges.emplace_back(idx1, idx2);
    }
    void PlaneSlicer::addEdgesToContour(std::vector<std::list<size_t>>& contour_edge_indices)
    {
        std::list<size_t> edge_indices;
        for(size_t i = 0; i < m_edges.size(); ++i) {
            edge_indices.push_back(i);
        }

        while(!edge_indices.empty()) { 
            std::list<size_t>& contour_indices = contour_edge_indices.emplace_back();
            size_t edge_index = edge_indices.front();
            edge_indices.pop_front();
            contour_indices.push_back(edge_index);
           
            std::vector<std::list<size_t>::iterator> edge_iterators;
            do{
                edge_iterators.clear();
                 const auto& last_edge = m_edges[contour_indices.back()];
                auto iter = edge_indices.begin();
                while(iter != edge_indices.end()) {
                    auto& next_edge = m_edges[*iter];
                    if ((last_edge.second == next_edge.first) ||
                        (last_edge.second == next_edge.second)) {
                            if(last_edge.second == next_edge.second){
                                std::swap(next_edge.first, next_edge.second);
                            }
                       edge_iterators.emplace_back(iter);
                    }
                    ++iter;
                }
                if(1 == edge_iterators.size()){
                    contour_indices.push_back(*edge_iterators[0]);
                    iter = edge_indices.erase(edge_iterators[0]);
                }
                else if(edge_iterators.size() > 1) {
                    polygui::g_logger->addLog("Error: Multiple edges found with the same endpoints.\n");
                }
            }while(1 == edge_iterators.size());

            if(m_edges[contour_indices.back()].second != m_edges[contour_indices.front()].first){

                polygui::g_logger->addLog("Warning: Contour is not closed.\n");
                do{
                    edge_iterators.clear();
                    const auto& front_edge = m_edges[contour_indices.front()];
                    auto iter = edge_indices.begin();
                    while(iter != edge_indices.end()) {
                        auto& next_edge = m_edges[*iter];
                        if ((front_edge.first == next_edge.first) ||
                            (front_edge.first == next_edge.second)) {
                                if(front_edge.first == next_edge.first){
                                    std::swap(next_edge.first, next_edge.second);
                                }
                        edge_iterators.emplace_back(iter);
                        }
                        ++iter;
                    }
                    if(1 == edge_iterators.size()){
                        // 找到连接边，执行后续操作
                        contour_indices.push_front(*edge_iterators[0]);
                        iter = edge_indices.erase(edge_iterators[0]);
                    }
                    else if(edge_iterators.size() > 1) {
                        polygui::g_logger->addLog("Error: Multiple edges found with the same endpoints.\n");
                    }
                }while(1 == edge_iterators.size());
            }
        }
        
    }

    void PlaneSlicer::addPointsFrame(const std::vector<std::list<size_t>>& contour_edge_indices,std::vector<polycore::Point3d>& points_direction)
    {
        const polycore::PolyPlane& plane = m_slice_param->getPlane();
        const auto& plane_normal = plane.getNormal();
        points_direction.resize(m_contour_points.size(),plane_normal);
        for(size_t i = 0; i < contour_edge_indices.size(); ++i) { 
            if(contour_edge_indices[i].empty())
                continue;
            const auto& edge_indices = contour_edge_indices[i];
            auto cur_iter = edge_indices.begin();
            auto next_iter = std::next(cur_iter);
            while(next_iter != edge_indices.end()) {
                size_t pt_idx =  m_edges[*next_iter].first;
                auto normal = (m_edge_normals[*cur_iter] + m_edge_normals[*next_iter]).normalized();
                auto dir_vec = (m_contour_points[m_edges[*next_iter].second] - m_contour_points[m_edges[*next_iter].first]).normalized();
                auto z_axis = normal.cross(dir_vec).normalized();
                
                if (z_axis.dot(plane_normal) < 0) {
                    z_axis = -z_axis;  
                }
                
                points_direction[pt_idx] = z_axis; 

                cur_iter = next_iter;
                ++next_iter;
            }
            if(m_edges[edge_indices.front()].first == m_edges[edge_indices.back()].second){
                auto cur_iter = edge_indices.begin();
                auto next_iter = std::prev(edge_indices.end());

                size_t pt_idx =  m_edges[*cur_iter].first;
                auto normal = (m_edge_normals[*cur_iter] + m_edge_normals[*next_iter]).normalized();
                auto dir_vec = (m_contour_points[m_edges[*cur_iter].second] - m_contour_points[m_edges[*cur_iter].first]).normalized();
                auto z_axis = normal.cross(dir_vec).normalized();

                if (z_axis.dot(plane_normal) < 0) {
                    z_axis = -z_axis; 
                }
                
                points_direction[pt_idx] = z_axis; 
            }else{
                {
                    auto cur_iter = edge_indices.begin();
                    size_t pt_idx =  m_edges[*cur_iter].first;
                    auto dir_vec = (m_contour_points[m_edges[*cur_iter].second] - m_contour_points[m_edges[*cur_iter].first]).normalized();
                    auto z_axis = m_edge_normals[*cur_iter].cross(dir_vec).normalized();

                    if (z_axis.dot(plane_normal) < 0) {
                        z_axis = -z_axis;  
                    }
                    
                    points_direction[pt_idx] = z_axis; 
                }
               {
                    auto next_iter = std::prev(edge_indices.end());
                    size_t pt_idx =  m_edges[*next_iter].second;
                    auto dir_vec = (m_contour_points[m_edges[*next_iter].second] - m_contour_points[m_edges[*next_iter].first]).normalized();
                    auto z_axis =  m_edge_normals[*next_iter].cross(dir_vec).normalized();
                    
                    if (z_axis.dot(plane_normal) < 0) {
                        z_axis = -z_axis; 
                    }
                    
                    points_direction[pt_idx] = z_axis; 
               }
                
            }
        }
    }
}