#pragma once    
#ifndef POLYCORE_POLYLINE_H
#define POLYCORE_POLYLINE_H   

#include "poly_geom.h"
#include "poly_vector.h"
#include <vector>

namespace polycore {

    class Polyline :public PolyGeom {
    public:
        Polyline() = default;
        Polyline(const std::string& name, const std::vector<Point3d>& vertices);
        ~Polyline() = default;

        // Specific properties and methods for route lines
        const std::vector<Point3d>& getVertices() const;
        void setVertices(const std::vector<Point3d>& vertices);
        
        /**
         * @brief Sample the polyline at equal intervals, keeping original points and adding new points 
         *        to ensure the maximum distance between points is less than the specified interval
         * @param interval The maximum distance between sample points
         * @return A new polyline with sampled points
         */
        Polyline sampleAtEqualIntervals(double interval) const;

        virtual void registerGeom(const std::string& name) override;
        virtual void updateVertices() override;
        
        const std::string& getName() const {return m_name;}
    protected:
        /**
         * @brief Calculate the total length of the polyline
         * @return The total length
         */
        double calculateLength() const;
        
        /**
         * @brief Calculate the position of a point at a specific distance along the polyline
         * @param distance The distance along the polyline
         * @return The point position
         */
        Point3d pointAtDistance(double distance) const;

        std::vector<Point3d> m_vertices;
    };

} // namespace polycore

#endif // POLYCORE_POLYLINE_H