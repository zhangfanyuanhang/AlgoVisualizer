#pragma once
#ifndef POLYALGO_SURFACE_SLICER_H
#define POLYALGO_SURFACE_SLICER_H

#include "layer_slicer.h"
#include "PolyCore/poly_mesh.h"

namespace polyalgo {

    class SurfaceSlicer : public LayerSlicer {
    public:
        SurfaceSlicer(const void* mesh);
        ~SurfaceSlicer() override;
        void slice(const std::unique_ptr<SliceParam>& param,std::unique_ptr<SliceData>& slice_data) override;
        void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) override;
        void setData(const void* mesh) override;

    private:
        const polycore::PolyMesh* m_mesh;
    };
}
#endif