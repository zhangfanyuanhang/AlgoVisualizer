
#pragma  once

#ifndef SLICE_PARAM_H
#define SLICE_PARAM_H   

#include <memory>
#include <string>
#include "algo_param.h"
#include "PolyCore/poly_plane.h"
#include "PolyCore/poly_mesh.h"

namespace polyalgo {

    /**
     * @brief SliceParam 类用于存储切片参数
     */
    class SliceParam :public AlgoParam {
        public:
        SliceParam() = default;
        virtual ~SliceParam() = default;

    };
    class PlaneSliceParam : public SliceParam
    {
      
        public:
        PlaneSliceParam() = default;    
        PlaneSliceParam(const polycore::PolyPlane& plane):m_plane(plane){};
        ~PlaneSliceParam() = default;

        inline void setPlane(const polycore::PolyPlane& plane){m_plane = plane;};
        inline const polycore::PolyPlane& getPlane() const {return m_plane;};
    
        polycore::PolyPlane m_plane;
    };

    class SurfaceSliceParam : public SliceParam
    {
        public:
        SurfaceSliceParam() = default;
        SurfaceSliceParam(const polycore::PolyMesh* mesh):m_mesh(mesh){};
        ~SurfaceSliceParam() = default;

        inline void setMesh(const polycore::PolyMesh* mesh){m_mesh = mesh;};
        inline const polycore::PolyMesh* getMesh() const {return m_mesh;};

        private:
        const polycore::PolyMesh* m_mesh;
    };
} // namespace polyalgo

#endif