#include "PolyCore/poly_line.h"
#include <cmath>
#include "polyscope/curve_network.h"


namespace polycore {

    Polyline::Polyline(const std::string& name, const std::vector<Point3d>& vertices) 
        : PolyGeom(name), m_vertices(vertices) {
    }

    void Polyline::registerGeom(const std::string& name)  {
        m_name = name;
        m_structure = polyscope::registerCurveNetworkLine(m_name, m_vertices);
        
    }
    
    void Polyline::updateVertices() {
        // For now, do nothing - polylines don't need vertex updates
        // This could be extended to support transformations if needed
    }
    
    const std::vector<Point3d>& Polyline::getVertices() const {
        return m_vertices;
    }

    void Polyline::setVertices(const std::vector<Point3d>& vertices) {
        m_vertices = vertices;
    }
    
    double Polyline::calculateLength() const {
        if (m_vertices.size() < 2) {
            return 0.0;
        }
        
        double length = 0.0;
        for (size_t i = 1; i < m_vertices.size(); ++i) {
            Vector3d segment = m_vertices[i] - m_vertices[i-1];
            length += segment.norm();
        }
        return length;
    }
    
    Point3d Polyline::pointAtDistance(double distance) const {
        if (m_vertices.size() < 2 || distance <= 0.0) {
            return m_vertices.front();
        }
        
        double currentDistance = 0.0;
        for (size_t i = 1; i < m_vertices.size(); ++i) {
            Vector3d segment = m_vertices[i] - m_vertices[i-1];
            double segmentLength = segment.norm();
            
            if (currentDistance + segmentLength >= distance) {
                // The point is on this segment
                double remainingDistance = distance - currentDistance;
                double ratio = remainingDistance / segmentLength;
                return m_vertices[i-1] + ratio * segment;
            }
            
            currentDistance += segmentLength;
        }
        
        // If distance is beyond the polyline length, return the last point
        return m_vertices.back();
    }
    
    Polyline Polyline::sampleAtEqualIntervals(double interval) const {
        if (m_vertices.size() < 2 || interval <= 0.0) {
            return Polyline(m_name + "_sampled", m_vertices);
        }
        
        std::vector<Point3d> sampledPoints;
        
        // Always add the first point
        sampledPoints.push_back(m_vertices.front());
        
        // Process each segment of the polyline
        double accumulatedDistance = 0.0;
        for (size_t i = 1; i < m_vertices.size(); ++i) {
            Vector3d segment = m_vertices[i] - m_vertices[i-1];
            double segmentLength = segment.norm();
            
            // If segment is longer than interval, subdivide it
            if (segmentLength > interval) {
                // Calculate how many subdivisions we need
                int numSubdivisions = static_cast<int>(std::ceil(segmentLength / interval));
                double actualInterval = segmentLength / numSubdivisions;
                
                // Add points along this segment (excluding the start point which is already added
                // and the end point which will either be the start of the next segment or the final point)
                for (int j = 1; j < numSubdivisions; ++j) {
                    double ratio = static_cast<double>(j) / numSubdivisions;
                    Point3d point = m_vertices[i-1] + ratio * segment;
                    sampledPoints.push_back(point);
                }
            }
            
            // Always add the endpoint of this segment (which is the start point of the next segment 
            // or the final point of the polyline)
            sampledPoints.push_back(m_vertices[i]);
        }
        
        return Polyline(m_name + "_sampled", sampledPoints);
    }

}