#ifndef POLYCORE_POLYGON_H
#define POLYCORE_POLYGON_H

#include <vector>
#include <string>
#include <map>

#include "poly_vector.h"
#include "poly_plane.h"
#include "poly_geom.h"

namespace polycore {
    class Polygon : public PolyGeom {
        protected:
            // Private constructor to prevent instantiation without parameters
            Polygon() = default;
            Polygon(const std::vector<polycore::Point3d>& points,
                const  std::vector<std::vector<size_t>>& edges,
                const std::vector<polycore::Point3d>& directions);
        
            
        public:
        
            virtual ~Polygon() = default;

            /**
             * @brief Get the contour points of the curve
             * @return A vector of contour points
             */
            const std::vector<polycore::Point3d>& getContourPoints() const ;
            /**
             * @brief Get the contour edges of the curve
             * @return A vector of pairs representing contour edges
             */
            const  std::vector<std::array<size_t, 2>>& getContourEdges() const ;
            /**
             * @brief Get the direction points of the curve
             * @return A vector of direction points
             */
            const std::vector<polycore::Point3d>& getPointsDirection() const ;

            const  std::vector<std::vector<size_t>>& getContourIndex() const ;

            //void setEnabled(bool enable) override;
            //bool isEnabled() override;
            virtual void registerGeom(const std::string& name) override;
            virtual void updateVertices() override;
        protected:
            std::vector<polycore::Point3d> m_contour_points;
            std::vector<std::vector<size_t>> m_contour_index;
            std::vector<polycore::Point3d> m_points_direction;
            std::vector<std::array<size_t, 2>> m_contour_edges;
    };
}  // namespace polycore

#endif // POLYCORE_POLYGON_H