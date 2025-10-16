#pragma once

#ifndef POLYALGO_SURFACE_OFFSET_H
#define POLYALGO_SURFACE_OFFSET_H

#ifndef IMATH_HALF_NO_LOOKUP_TABLE
#define IMATH_HALF_NO_LOOKUP_TABLE
#endif

#include <vector>
#include <memory>
#include <map>
#include <algorithm>
#include <cmath>

#include "openvdb/openvdb.h"
#include "openvdb/tools/MeshToVolume.h"
#include "openvdb/tools/VolumeToMesh.h"
#include "openvdb/tools/LevelSetFilter.h"
#include "openvdb/tree/ValueAccessor.h"
#include "openvdb/tools/LevelSetRebuild.h"
#include <openvdb/tools/FastSweeping.h>
#include <openvdb/tools/Morphology.h>
#include <openvdb/tools/GridTransformer.h>
#include <openvdb/math/Mat3.h>
#include <openvdb/tools/ParticlesToLevelSet.h>

#include <CGAL/boost/graph/graph_traits_Surface_mesh.h>
#include <CGAL/boost/graph/iterator.h>
#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
#include <CGAL/Surface_mesh.h>
#include <CGAL/Polygon_mesh_processing/triangulate_faces.h>
#include <CGAL/AABB_tree.h>
#include <CGAL/AABB_traits.h>
#include <CGAL/AABB_segment_primitive.h>
#include <CGAL/AABB_face_graph_triangle_primitive.h>
#include <CGAL/Polygon_mesh_processing/clip.h>
#include <CGAL/Side_of_triangle_mesh.h>
#include <CGAL/Polygon_mesh_processing/connected_components.h>


#include "PolyCore/poly_vector.h"
#include "offset_param.h"
#include "offset_data.h"
#include "geom_algo.h"
#include "PolyCore/tri_mesh.h"
#include "offset.h"
#include "particle_list.h"

namespace polyalgo {
    namespace PMP = CGAL::Polygon_mesh_processing;
    
    class SurfaceOffset : public Offset {

        typedef CGAL::Exact_predicates_inexact_constructions_kernel Kernel;
        typedef Kernel::Point_3 Point_3;
        typedef Kernel::Vector_3 Vector_3;
        typedef Kernel::Segment_3 Segment_3;
        typedef Kernel::Triangle_3 Triangle_3;
        typedef Kernel::Ray_3 Ray_3;
        typedef CGAL::Surface_mesh<Point_3> Mesh;
        typedef CGAL::AABB_tree<CGAL::AABB_traits<Kernel, 
        CGAL::AABB_segment_primitive<Kernel, std::vector<CGAL::Segment_3<Kernel>>::iterator>>> SegmentAABBTree;
        typedef CGAL::AABB_tree<CGAL::AABB_traits<Kernel, CGAL::AABB_face_graph_triangle_primitive<Mesh>>> FaceAABBTree;

        typedef boost::graph_traits<Mesh>::vertex_descriptor vertex_descriptor;
        typedef boost::graph_traits<Mesh>::face_descriptor face_descriptor;
        typedef boost::graph_traits<Mesh>::halfedge_descriptor halfedge_descriptor;

        using Vec3s = openvdb::Vec3s;
        using Vec3I = openvdb::Vec3I;
        using Vec4I = openvdb::Vec4I;

        enum FACE_TYPE {
            FACE_NONE = 0,
            FACE_TRIANGLE = 3,
            FACE_QUAD = 4
        };
    public:
        SurfaceOffset(const void* mesh);
        ~SurfaceOffset() = default;


        // 计算偏移曲面
        void offset(const std::unique_ptr<OffsetParam>& param,std::unique_ptr<OffsetData>& data);
        void offset(std::unique_ptr<SurfaceOffsetData>& data);
        void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) override;
        void setData(const void* mesh)  override;
        

    private:
        void createTransform();
        void createGrid();
        
    void offsetMesh(float offsetDistance,
        std::vector<Vec3s>& outVertices,
        std::vector<Vec3I>& outTriangles,
        float voxelSize = 1.0f,
        float halfBandWidth = 3.0f);

        void offsetMesh(std::vector<Vec3s>& outVertices,
        std::vector<Vec4I>& outQuads);

        void convert();
        

    private:
        //多分辨率金字塔法
        openvdb::FloatGrid::Ptr fastLargeOffset(
        const std::vector<openvdb::Vec3s>& points,
        const std::vector<openvdb::Vec3I>& triangles,
        float baseVoxelSize,
        float offsetDistance);
        void generateBoundaryTube(ParticleList& particles,
            float radius, float voxelSize,
            std::vector<openvdb::Vec3s>& outVertices,
            std::vector<openvdb::Vec4I>& outQuads);
        bool convertToCGALMesh(const std::vector<Vec3s>& vertices, const std::vector<Vec3I>& triangles, const std::vector<Vec4I>& quads, Mesh& mesh);
        void convertToOffsetData(std::vector<Vec3s>& vertices, std::vector<Vec3I>& triangles, std::vector<Vec4I>& quads,std::unique_ptr<SurfaceOffsetData>& data);
        void convertToOffsetData(Mesh& mesh,std::unique_ptr<SurfaceOffsetData>& data);
        void convertToOffsetData(Mesh& positive_mesh,Mesh& negative_mesh,std::unique_ptr<SurfaceOffsetData>& data);

        // void getNoClosedOffsetMesh(Mesh& closed_mesh, Mesh& no_closed_mesh, Mesh& positive_mesh, Mesh& negative_mesh);
        void getNoClosedOffsetMesh2(Mesh& closed_mesh, Mesh& no_closed_mesh, Mesh& positive_mesh, Mesh& negative_mesh);

        void getPositiveNegativeOffsetMesh(Mesh& closed_mesh,Mesh& no_closed_mesh, Mesh& positive_mesh, Mesh& negative_mesh);
     
    
    private:
        const polycore::PolyMesh* m_mesh;
        std::vector<Vec3s> m_vertices;
        std::vector<Vec3I> m_triangles;
        std::vector<Vec4I> m_quads;

        const SurfaceOffsetParam* m_offset_param;

        openvdb::math::Transform::Ptr m_transform;
        openvdb::FloatGrid::Ptr m_grid;

        FACE_TYPE m_face_type;

        float m_voxel_size;
        float m_half_band_width;
    };
}


#endif