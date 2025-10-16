#pragma once 

#ifndef POLYAM_AMPARAMTER_H
#define POLYAM_AMPARAMTER_H

#include <string>
#include <array>
#include <iostream>
#include <any>
#include "AMUtils.h"


namespace polyam
{
    class AMParameter
    {
    public:
        AMParameter(const std::string& name):m_name(name){}
        virtual ~AMParameter() = default;

        std::string m_name;
        bool m_isValid = false;

       
    };
    class AMSliceParam : public AMParameter
    {
    public:
        AMSliceParam(const std::string& name):AMParameter(name){}
       virtual ~AMSliceParam() = default;
       
    };

    class AMLayerSliceParam : public AMSliceParam
    {
        public:
            AMLayerSliceParam(const std::string& name):AMSliceParam(name){}
           virtual ~AMLayerSliceParam() = default;

           
        public:
            float m_start_height=0.0;
            float m_end_height=0.0;
            float m_thickness=0.0;
    };

    class AMPlaneSliceParam : public AMLayerSliceParam
    {
        public:
            AMPlaneSliceParam(const std::string& name):AMLayerSliceParam(name){}
            ~AMPlaneSliceParam() = default;

             
        public:
            std::array<float,3> m_direction = {0.0,0.0,1.0};
            std::array<float,3> m_origin = {0.0,0.0,0.0};
    };
    class AMSurfaceSliceParam : public AMLayerSliceParam
    {
        public:
            AMSurfaceSliceParam(const std::string& name):AMLayerSliceParam(name){}
            ~AMSurfaceSliceParam() = default;
            
        public:
            void* m_surface = nullptr;
    };
    class AMSurfaceOffsetParam : public AMParameter
    {
        public:
            AMSurfaceOffsetParam(const std::string& name):AMParameter(name){}
            ~AMSurfaceOffsetParam() = default;
           
        public:
            float m_start_height=0.0;
            float m_end_height=0.0;
            float m_offset_step=0.0;

            float m_voxel_size = 1.0f;
            float m_band_width = 3.0f;
    };

    class AMSkeleton2DParam : public AMParameter { 
        public:
        AMSkeleton2DParam(const std::string& name):AMParameter(name){}

        ~AMSkeleton2DParam() = default;

        public:
            float m_prune_factor = 1.0f;
    };

    class AMDecomposition2DParam : public AMParameter { 
    public:
    AMDecomposition2DParam(const std::string& name):AMParameter(name){}

    ~AMDecomposition2DParam() = default;

    public:
        float m_decomp_factor = 1.0f;
    };
}
#endif