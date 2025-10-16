#include "PolyCore/poly_gon2d.h"  // 修改为小写字母和下划线分隔

namespace polycore {
    
     Polygon2D::Polygon2D(const std::vector<polycore::Point3d>& points,
                   const  std::vector<std::vector<size_t>>& edges,
                   const std::vector<polycore::Point3d>& directions,
                   const PolyPlane& plane)
            : Polygon(points,edges,directions),m_plane(plane)
    {
        computeContourPoints2D(points);
    }

    Polygon2D::Polygon2D(const std::vector<polycore::Point2d>& points,
                   const std::vector<std::vector<size_t>>& edges,
                   const PolyPlane& plane)
    {
        const Matrix3d& frame = plane.getFrameMatrix();
        const Vector3d& origin = plane.getClosestPointToOrigin();
        std::copy(edges.begin(),edges.end(),std::back_inserter(m_contour_index));
        for(int i=0;i<points.size();i++){
            Vector3d point = origin + frame * Vector3d(points[i].x(),points[i].y(),1.0);
            m_contour_points.push_back(point);
        }
        m_plane = plane;

        for(const auto& edge : m_contour_index){
            for(size_t i = 1; i < edge.size(); i++){
                m_contour_edges.push_back(std::array<size_t, 2>{edge[i-1], edge[i]});
            }
        }
    }
    /**
     * @brief Get the 2D contour points of the line
     * @return A vector of 2D contour points
     */
    const std::vector<polycore::Point2d>& Polygon2D::getContourPoints2D() const {
        return m_contour_points2d;
    } 
     const  std::vector<std::array<size_t, 2>>& Polygon2D::getContourEdges() const {
        return m_contour_edges;
     }
     
    void Polygon2D::computeContourPoints2D(const std::vector<polycore::Point3d>& points)
    {
        m_contour_points2d.clear();
        m_contour_points2d.reserve(points.size());

        const auto& n = m_plane.getNormal();

        Vector3d ref = (std::abs(n.z()) < 0.9) ? Vector3d::UnitZ() : Vector3d::UnitY();
        Vector3d u = n.cross(ref).normalized();
        Vector3d v = n.cross(u).normalized();

        Vector3d origin = m_plane.getClosestPointToOrigin();

        for(const auto& pt : points) {
            Vector3d vec = pt - origin;
            double x = vec.dot(u);
            double y = vec.dot(v);
            m_contour_points2d.emplace_back(x, y);
        }
    }
}