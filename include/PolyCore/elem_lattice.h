#ifndef ELEM_LATTICE_H
#define ELEM_LATTICE_H

#include <vector>
#include "poly_geom.h"

namespace polycore {
    class ElemLattice :public PolyGeom {
    public:
        ElemLattice();
        virtual ~ElemLattice() = default;
        // Properties and methods for volume mesh

        virtual void registerGeom(const std::string& name) override;
        
    };
}  // namespace polycore

#endif // ELEM_LATTICE_H