
#pragma once

#ifndef SLICE_DATA_H
#define SLICE_DATA_H        

#include <vector>
#include <tuple>
#include <memory>
#include "PolyCore/poly_plane.h"
#include "PolyCore/poly_vector.h"
#include "PolyCore/poly_gon.h"
#include "PolyAlgo/algo_data.h"
#include "PolyCore/poly_mesh.h"

namespace polyalgo {

    /**
     * @brief SliceData 类用于存储切片数据
     */
    class SliceData :public AlgoData {      
    public:
        SliceData() = default;
       virtual  ~SliceData() = default;

       virtual void getData(std::vector<std::unique_ptr<polycore::PolyGeom>>& geoms)=0;
        
    };

    class PlaneSliceData : public SliceData
    {
    public:
        PlaneSliceData(const polycore::PolyPlane& plane);
        ~PlaneSliceData() = default;

        void getData(std::vector<std::unique_ptr<polycore::PolyGeom>>& borders) override;

        std::vector<std::tuple<std::vector<polycore::Point3d>,
        std::vector<std::vector<size_t>>,
        std::vector<polycore::Point3d>>> m_new_contours;


    private:
        polycore::PolyPlane m_plane;
    };

    class SurfaceSliceData : public SliceData
    {
    public:
        SurfaceSliceData(const polycore::PolyMesh* mesh);
        ~SurfaceSliceData() = default;
        
        void getData(std::vector<std::unique_ptr<polycore::PolyGeom>>& meshes) override;

        std::vector<std::unique_ptr<polycore::PolyMesh>> m_new_meshes;

        private:
        const polycore::PolyMesh* m_mesh;
    };

} // namespace polyalgo

#endif // SLICE_DATA_H