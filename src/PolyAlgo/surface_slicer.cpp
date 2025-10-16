#include "PolyAlgo/surface_slicer.h"
#include "PolyCore/poly_mesh.h"
#include "PolyCore/poly_core.h"
#include "PolyGUI/poly_gui.h"
#include "PolyUtils/poly_utils.h"
#include "PolyAlgo/algo_data.h"
#include "PolyAlgo/algo_param.h"
#include "PolyCore/poly_mesh.h"
#include "PolyCore/poly_core.h"

namespace polyalgo {

    SurfaceSlicer::SurfaceSlicer(const void* mesh):LayerSlicer(mesh)
    {
        m_mesh = nullptr;
        if(nullptr != mesh ){
            m_mesh = static_cast<const polycore::PolyMesh*>(mesh);
        }
    }
    SurfaceSlicer::~SurfaceSlicer()
    {
    }
    void SurfaceSlicer::slice(const std::unique_ptr<SliceParam>& param,std::unique_ptr<SliceData>& slice_data)
    {
        const SurfaceSliceParam* surface_slice_param = dynamic_cast<const SurfaceSliceParam*>(param.get());
        slice_data = std::make_unique<SurfaceSliceData>(surface_slice_param->getMesh());
       


    }
    void SurfaceSlicer::execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data)
    {
    }
    void SurfaceSlicer::setData(const void* mesh)
    {
    }
}
