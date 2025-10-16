#ifndef POLYCORE_POLYGON3D_H
#define POLYCORE_POLYGON3D_H

#include "poly_gon.h"

namespace polycore {
    class Polygon3D : public Polygon {
    private:
        Polygon3D() = default;  // Default constructor is private to prevent instantiation without parameters
    public:
        ~Polygon3D() override = default;
        Polygon3D(const std::vector<polycore::Point3d>& points,
                  const  std::vector<std::vector<size_t>>& edges,
                  const std::vector<polycore::Point3d>& directions);
        
       
    };
}  // namespace polycore

#endif // POLYCORE_POLYGON3D_H