#pragma once
#ifndef POLYALGO_LAYER_SLICER_H
#define POLYALGO_LAYER_SLICER_H

#include "slicer.h"  
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <set>
#include <tuple>
#include <algorithm>

#include "slice_data.h"
#include "slice_param.h"
#include "PolyCore/poly_vector.h"
#include "PolyCore/poly_plane.h"


namespace polyalgo {

    class LayerSlicer : public Slicer {
        protected:
        LayerSlicer(const void * persistent) : Slicer(persistent) {}
    public:
        //LayerSlicer();
        virtual ~LayerSlicer() = default;
        virtual void slice(const std::unique_ptr<SliceParam>& param,std::unique_ptr<SliceData>& slice_data) = 0;
       
        virtual void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) = 0;
        virtual void setData(const void*)  = 0;
    protected:
       
        polycore::PolyPlane computePlane() ;
       void buildContourMap(const std::vector<polycore::Point2d>& projected_points,std::map<int, std::vector<size_t>>& contour_map);
       double signedArea(const std::vector<polycore::Point2d>& projected_points,const std::vector<std::pair<size_t, size_t>>& edges) ;
       
        
        bool pointInPolygon(const polycore::Point2d& pt, const std::vector<std::pair<size_t, size_t>>& indices,
                            const std::vector<polycore::Point2d>& points) ;
        
       
        
        void flattenContourMap(std::map<int, std::vector<size_t>>& contour_map);
        
        std::map<int, std::vector<size_t>> filterOuterContours(const std::map<int, std::vector<size_t>>& contour_map) ;
        
        void adjustContourDirection(const std::vector<polycore::Point2d>& contour_points,
            const std::map<int, std::vector<size_t>>& contour_map);
       
        int point_in_polygon(const polycore::Point2d& p,
                    const std::vector<std::pair<size_t, size_t>>& indices,
                     const std::vector<polycore::Point2d>& points,
                     double eps = 1e-10);
         bool on_segment(const polycore::Point2d& p,
                        const polycore::Point2d& a,
                        const polycore::Point2d& b,
                        double eps = 1e-10);

        void connectContourEdges();

       void spliteContourWithPlane(
        std::vector<std::tuple<std::vector<polycore::Point3d>,
        std::vector<std::vector<size_t>>,
        std::vector<polycore::Point3d>>>& new_contours);
    protected:
        std::vector<polycore::Point3d> m_contour_points;
        std::vector<std::vector<std::pair<size_t,size_t>>> m_contour_edges;
        std::vector<polycore::Point3d> m_points_direction;

    };

}
#endif