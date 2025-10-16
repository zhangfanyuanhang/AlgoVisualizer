
#include "PolyAlgo/skeleton_data.h"
#include "PolyCore/poly_line2d.h"

namespace polyalgo{

    void Skeleton2DData::getData(std::vector<std::unique_ptr<polycore::Polyline>>& polylines) 
    {
        std::string name = "skeleton_";
        for(int i=0;i<branches.size();i++){
            std::vector<polycore::Point2d> polyline_vertices;
            for(int j=0;j<branches[i].size();j++){
                polyline_vertices.push_back(vertices[branches[i][j]]);
            }
            
            polylines.push_back(std::make_unique<polycore::Polyline2D>(name + std::to_string(i),plane,polyline_vertices));
        }
    }
}