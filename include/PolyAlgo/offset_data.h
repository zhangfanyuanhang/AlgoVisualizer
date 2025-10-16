#pragma once
#ifndef POLYALGO_OFFSET_DATA_H
#define POLYALGO_OFFSET_DATA_H

#include <vector>
#include <tuple>
#include <memory>
#include <Eigen/Dense>
#include <Eigen/Core>
#include "PolyCore/poly_mesh.h"
#include "PolyAlgo/algo_data.h"

namespace polyalgo{


    class  OffsetData:public AlgoData
    {
    public:
        OffsetData(std::string name):m_name(name){};
        virtual ~ OffsetData()= default;

        virtual void getData(std::unique_ptr<polycore::PolyMesh>& positive_mesh,std::unique_ptr<polycore::PolyMesh>& negative_mesh) =0;

        std::string m_name;
    };
    

    class SurfaceOffsetData : public OffsetData
    {
    public: 
        SurfaceOffsetData(std::string name):OffsetData(name){};
        virtual ~SurfaceOffsetData() = default;

        virtual void getData(std::unique_ptr<polycore::PolyMesh>& positive_mesh,std::unique_ptr<polycore::PolyMesh>& negative_mesh) override;


        // Eigen::MatrixXd m_vertices;
        // Eigen::MatrixXi m_faces;

        Eigen::MatrixXd m_positive_vertices;
        Eigen::MatrixXi m_positive_faces;

        Eigen::MatrixXd m_negative_vertices;
        Eigen::MatrixXi m_negative_faces;
    };
    
    
}

#endif // POLYALGO_OFFSET_DATA_H