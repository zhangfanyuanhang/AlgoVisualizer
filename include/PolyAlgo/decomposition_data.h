# pragma once

#ifndef POLYALGO_DECOMPOSITION_DATA_H
#define POLYALGO_DECOMPOSITION_DATA_H 

#include "algo_data.h"
#include "PolyCore/poly_plane.h"
#include "PolyCore/poly_gon.h"


namespace polyalgo{

    class DecompositionData :public AlgoData {      
    public:
        DecompositionData() = default;
       virtual  ~DecompositionData() = default;

       virtual void getData(std::vector<std::unique_ptr<polycore::Polygon>>& polygons)=0;
        
    };

    class Decomposition2DData : public DecompositionData
    {
    public:
        Decomposition2DData() = default;
        ~Decomposition2DData() = default;

        void getData(std::vector<std::unique_ptr<polycore::Polygon>>& polygons) override;
     
        std::vector<std::vector<std::vector<std::pair<size_t,size_t>>>> m_contours;
        std::vector<polycore::Vector2d> m_vertices;
        polycore::PolyPlane m_plane;
    };

}


#endif