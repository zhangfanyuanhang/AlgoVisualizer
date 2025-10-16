#include "PolyCore/elem_lattice.h"  // 修改为小写字母和下划线分隔

// Implementations of VolumeMesh functions

namespace polycore {

    ElemLattice::ElemLattice():PolyGeom() {
        // Initialize member variables here
    }

     void ElemLattice::registerGeom(const std::string& name){
        m_name = name;

     }
     
     

}