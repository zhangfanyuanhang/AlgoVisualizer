
#include "PolyAlgo/slice_data.h"
#include "PolyCore/poly_gon2d.h"

namespace polyalgo {


    PlaneSliceData::PlaneSliceData(const polycore::PolyPlane& plane):m_plane(plane)
     {
     }

    void  PlaneSliceData::getData(std::vector<std::unique_ptr<polycore::PolyGeom>>& borders)
    {

        for (auto& contour : m_new_contours) { 
            std::unique_ptr<polycore::Polygon> poly_curve = std::make_unique<polycore::Polygon2D>(
            std::get<0>(contour), std::get<1>(contour), std::get<2>(contour), m_plane);
            borders.push_back(std::move(poly_curve));
        }
    }


    SurfaceSliceData::SurfaceSliceData(const polycore::PolyMesh* mesh):m_mesh(mesh)
    {
    }

    void SurfaceSliceData::getData(std::vector<std::unique_ptr<polycore::PolyGeom>>& meshes)
    {
        
    }
}