#ifndef POLYCORE_POLYGON2D_H
#define POLYCORE_POLYGON2D_H

#include "poly_plane.h"
#include "poly_gon.h"

namespace polycore {
    class Polygon2D : public Polygon {
        private:
        // Private constructor to prevent instantiation without parameters
        Polygon2D() = default;
    public:
        ~Polygon2D() override = default;

        Polygon2D(const std::vector<polycore::Point3d>& points,
                   const std::vector<std::vector<size_t>>& edges,
                   const std::vector<polycore::Point3d>& directions,
                   const PolyPlane& plane);

        Polygon2D(const std::vector<polycore::Point2d>& points,
                   const std::vector<std::vector<size_t>>& edges,
                   const PolyPlane& plane);

        /**
         * @brief Get the 2D contour points of the line
         * @return A vector of 2D contour points
         */
        const std::vector<polycore::Point2d>& getContourPoints2D() const;
        const  std::vector<std::array<size_t, 2>>& getContourEdges() const ;
        inline const PolyPlane& getPlane()const{ return m_plane;}

    private:
        void computeContourPoints2D(const std::vector<polycore::Point3d>& points);
    private:
        PolyPlane m_plane;
        std::vector<polycore::Point2d> m_contour_points2d;  // Points defining the line
    };
}  // namespace polycore

#endif // POLYCORE_POLYGON2D_H