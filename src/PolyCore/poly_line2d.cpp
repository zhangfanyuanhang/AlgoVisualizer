#include "PolyCore/poly_line2d.h"  // 修改为小写字母和下划线分隔

namespace polycore {
    // Implementations of PolyRouteLine2D functions
    Polyline2D::Polyline2D(const std::string& name,const PolyPlane& plane,const std::vector<Point2d> &vertices):
    m_plane(plane),m_vertices2d(vertices){
            m_name = name;
            projectToPlane();
    }

    void Polyline2D::projectToPlane()
    {
        if(!m_vertices2d.empty()){
            Vector3d planeOrigin = m_plane.getClosestPointToOrigin();
            Matrix3d frame = m_plane.getFrameMatrix();
            m_vertices.resize(m_vertices2d.size());
            for(int i=0;i<m_vertices2d.size();i++){
                m_vertices[i] = planeOrigin + m_vertices2d[i].x() * frame.col(0) + m_vertices2d[i].y() * frame.col(1);
            }
        }       
    }

}