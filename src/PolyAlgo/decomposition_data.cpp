
#include "PolyAlgo/decomposition_data.h"
#include "PolyCore/poly_gon2d.h"


namespace polyalgo { 

    void Decomposition2DData::getData(std::vector<std::unique_ptr<polycore::Polygon>>& polygons) {
        
        for(int i=0;i<m_contours.size();i++){
            std::vector<std::vector<size_t>> contours;
            std::vector<polycore::Vector2d> vertices;
            for(int j=0;j<m_contours[i].size();j++){
                std::vector<size_t> contour;
                size_t edge_size = m_contours[i][j].size();
                for(int k=0;k<edge_size;k++){
                    contour.push_back(vertices.size());
                    vertices.push_back(m_vertices[m_contours[i][j][k].first]);
                }
                contour.push_back(vertices.size());
                vertices.push_back(m_vertices[m_contours[i][j][edge_size-1].second]);
                
                contours.push_back(contour);
            }
            std::unique_ptr<polycore::Polygon2D> polygon = std::make_unique<polycore::Polygon2D>(vertices,contours,m_plane);
            polygons.push_back(std::move(polygon));
        }
    }

}