#pragma once

#ifndef POLYAM_AMUTILS_h
#define POLYAM_AMUTILS_h

#include <vector>

namespace polyam{

     extern const double EPSILON;

    enum ENTITY_TYPE {
        OBJ_UNKNOWN = 0,
        MESH = 1,
        AM_VOLUME = 2,
        AM_LAYER = 3,
        AM_REGION = 4,
        AM_MESH = 5,
        AM_ROUTE = 6,
    };
    enum ALGO_TYPE {
        ALGO_UNKNOWN = 0,
        PLANE_SLICER = 1,
        SURFACE_SLICER = 2,
        SURTACE_OFFSET = 3,
        SKELETON2D = 4,
        DECOMPOSITION2D = 5,
    };
    
}

#endif
