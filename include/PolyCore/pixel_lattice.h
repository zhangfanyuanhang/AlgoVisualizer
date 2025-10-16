#ifndef PIXEL_LATTICE_H
#define PIXEL_LATTICE_H

#include <vector>
#include "elem_lattice.h"

namespace polycore {
    class PixelLattice:public ElemLattice {
    public:
        std::vector<std::vector<float>> array2D;
    };
}  // namespace polycore

#endif // PIXEL_LATTICE_H