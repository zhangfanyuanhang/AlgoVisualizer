#include "PolyCore/poly_gon.h" 
#include "PolyCore/poly_gon2d.h"
#include "PolyCore/poly_gon3d.h"

#include "polyscope/curve_network.h"


namespace polycore {
    // Implementations of PolyCurve functions
     Polygon::Polygon(const std::vector<polycore::Point3d>& points,
                  const  std::vector<std::vector<size_t>>& edges,
                  const std::vector<polycore::Point3d>& directions)
            :m_contour_points(points), m_contour_index(edges), m_points_direction(directions) {
        for(const auto& edge : m_contour_index){
            for(size_t i = 1; i < edge.size(); i++){
                m_contour_edges.push_back(std::array<size_t, 2>{edge[i-1], edge[i]});
            }
        }
    }
   
    void  Polygon::registerGeom(const std::string& name){
        m_name = name;
        PolyGeom::remove();
         
        m_structure = polyscope::registerCurveNetwork(m_name,
                m_contour_points, m_contour_edges);
        
    }
    void Polygon::updateVertices(){
       
    }

    // void  Polygon::setEnabled(bool enable){
    //     PolyGeom::setEnabled(enable);
    // }
    // bool  Polygon::isEnabled(){
    //     return PolyGeom::isEnabled();
    // }
       /**
     * @brief Get the contour points of the curve
     * @return A vector of contour points
     */
    const std::vector<polycore::Point3d>&  Polygon::getContourPoints() const {
        return m_contour_points;
    }       
    /**
     * @brief Get the contour edges of the curve
     * @return A vector of pairs representing contour edges
     */
    const  std::vector<std::array<size_t,2>>&  Polygon::getContourEdges() const {
        return m_contour_edges;
    }
    /**
     * @brief Get the direction points of the curve
     * @return A vector of direction points
     */
    const std::vector<polycore::Point3d>&  Polygon::getPointsDirection() const {
        return m_points_direction;
    }

    const  std::vector<std::vector<size_t>>& Polygon::getContourIndex() const{
        return m_contour_index;
    } 
}