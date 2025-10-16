#ifndef POLYCORE_ROUTE_LINE3D_H
#define POLYCORE_ROUTE_LINE3D_H

#include "poly_line.h"
#include "poly_vector.h"
#include <vector>

namespace polycore {
    class Polyline3D : public Polyline {
    public:
        Polyline3D() = default;
        Polyline3D(const std::string& name, const std::vector<Point3d>& vertices);
        // Specific properties and methods for 3D route lines

        Polyline3D(const Polyline& poly_line);
    };
}  // namespace polycore

#endif // #define POLYCORE_ROUTE_LINE3D_H