# pragma once
#ifndef POLYALGO_SKELETON2D_H  
#define POLYALGO_SKELETON2D_H

#include <boost/geometry.hpp>
#include <boost/geometry/geometries/geometries.hpp> 
#include <boost/geometry/index/rtree.hpp>
#include <boost/polygon/polygon.hpp>
#include "boost/polygon/voronoi.hpp"


#include "skeleton.h"
#include "skeleton_data.h"
#include "skeleton_param.h"
#include "PolyCore/poly_gon2d.h"


namespace boost {
	namespace polygon {
		namespace detail {
			template <typename T>
			struct my_voronoi_ctype_traits;

			template <>
			struct my_voronoi_ctype_traits<int64_t> {
				typedef int64_t int_type;
				typedef int64_t int_x2_type;
				typedef uint64_t uint_x2_type;
				typedef extended_int<128> big_int_type;
				typedef double_t fpt_type;
				typedef extended_exponent_fpt<fpt_type> efpt_type;
				typedef ulp_comparison<fpt_type> ulp_cmp_type;
				typedef type_converter_fpt to_fpt_converter_type;
				typedef type_converter_efpt to_efpt_converter_type;
			};
		}
	}
}

namespace polyalgo {

    // 二维骨架算法类
    class Skeleton2D : public Skeleton {

        using Point2i = boost::geometry::model::point<int64_t, 2, boost::geometry::cs::cartesian> ;
        using Polygon2i = boost::geometry::model::polygon<Point2i> ;
        using voronoi_diagram = boost::polygon::voronoi_diagram<double_t>;
        using voronoi_cell = boost::polygon::voronoi_cell<double_t>;
        using voronoi_edge = boost::polygon::voronoi_edge<double_t>;
        using voronoi_vertex = boost::polygon::voronoi_vertex<double_t>;
        using source_category = boost::polygon::SourceCategory;

        // 定义宏：将浮点数乘以1000
        #define UM2MM(x) double((x) * 1e-3f)
        // 定义宏：将浮点数乘以0.001
        #define MM2UM(x) int64_t((x) * 1e3f)

        enum SkelType {
            SKEL_UNKNOWN = 0,
            SKEL_EDGE = 8,
            SKEL_EDGE_BRANCH = 9, //骨架分支 /
            SKEL_EDGE_TRUNK = 10, //骨架主干 ------

            SKEL_VERTEX_SKL = 11, //骨架点 -
            SKEL_VERTEX_FORK = 12, //骨架分支点 o
            SKEL_VERTEX_END = 13, // 骨架端点 0
		};
    public:
        Skeleton2D() = default;
        Skeleton2D(const void * persistent) ;
       
        virtual ~Skeleton2D() = default;

        virtual void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) override;
        virtual void setData(const void*)  override;

        void decomposition(const std::unique_ptr<AlgoParam>& param,std::vector<std::pair<size_t,size_t>>& decomp_edges);
    private:
        void constructPolygon(); 
        void constructVoronoi();
        void constructSkeletonEdges();
        void constructSkeletonVertices();
        void constructSkeletonBranches();
        void travelSkeletonEndEdges(const voronoi_vertex* vertex,std::vector<const voronoi_edge*>& edges);
        bool pruneSkeletonEdges();
        void convertSkeleton(Skeleton2DData* skeletonData);

        double pointToLineSegmentDistance(const polycore::Point2d& P,
            const polycore::Point2d& A,const polycore::Point2d& B,polycore::Point2d& closestPoint);
        double getBranchLength(const std::vector<const voronoi_edge*>& branch);
        double getVertexRadius(const voronoi_vertex* vertex);

        void constructSupportEdges(std::vector<std::pair<size_t,size_t>>& support_edges);
        void constructSupportEdges(Skeleton2DData* skeletonData);
        void getForkSupportVertex(const voronoi_vertex* vertex,std::set<size_t>& supports);
        void getForkSupportEdges(const voronoi_vertex* vertex,const std::set<size_t>& support_vertex,
        std::vector<std::pair<size_t,size_t>>& support_edges);
    private:
        voronoi_diagram m_voronoiDiagram;
        Polygon2i m_polygons2i;
        ///骨架边集合
		std::deque<std::deque<const voronoi_vertex*>> m_branches;

        Skeleton2DParam* m_param;
        std::map<size_t,std::pair<size_t,size_t>> m_sourcePoint;
    };

}


#endif // POLYALGO_SKELETON2D_H