#ifndef POLYCORE_ROUTE_LINE2D_H
#define POLYCORE_ROUTE_LINE2D_H

#include "poly_line.h"
#include "poly_plane.h"

namespace polycore {
    class Polyline2D : public Polyline {
    public:
        // Specific properties and methods for 2D route lines
        Polyline2D(const std::string& name,const PolyPlane& plane,const std::vector<Point2d> &vertices);
        ~Polyline2D() = default;
    
        void projectToPlane();
    private:
        // Private members and methods for 2D route lines
        PolyPlane m_plane;
        std::vector<Point2d> m_vertices2d;
    };
}  // namespace polycore

#endif // ROUTE_LINE2D_H