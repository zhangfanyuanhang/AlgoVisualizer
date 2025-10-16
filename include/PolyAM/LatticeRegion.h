// PolyGridRegion.h
#ifndef POLYAM_LATTICEREGION_H
#define POLYAM_LATTICEREGION_H

#include "AMregion.h"
#include <vector>  // 添加: 用于支持 std::vector

namespace polyam {
    class LatticeRegion : public AMRegion {
    public:

        
        std::vector<std::vector<float>> array2D;


        virtual std::string getName() const override {return m_name;};

       
    };
}  // namespace polycore

#endif // LATTICE_REGION_H