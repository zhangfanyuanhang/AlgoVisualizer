#include "PolyCore/poly_gon3d.h"  // 修改为小写字母和下划线分隔

namespace polycore {
     Polygon3D::Polygon3D(const std::vector<polycore::Point3d>& points,
                  const  std::vector<std::vector<size_t>>& edges,
                  const std::vector<polycore::Point3d>& directions)
            : Polygon(points,edges,directions) {}
        
}