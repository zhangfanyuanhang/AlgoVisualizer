#include "PolyCore/poly_line3d.h"  // 修改为小写字母和下划线分隔

namespace polycore {
    Polyline3D::Polyline3D(const std::string& name, const std::vector<Point3d>& vertices) 
        : Polyline(name, vertices) {
    }
    Polyline3D::Polyline3D(const Polyline& poly_line) : Polyline(poly_line.getName(), poly_line.getVertices()) {
    }
    // Implementations of PolyRouteLine3D functions
}