#pragma once

#ifndef POLYALGO_DECOMPOSITION2D_H
#define POLYALGO_DECOMPOSITION2D_H

#include <memory>
#include "decomposition.h"
#include "Skeleton2D.h"
#include "decomposition_data.h"


namespace polyalgo{

    class Decomposition2D : public Decomposition
    {
    private:
        /* data */
    public:
        Decomposition2D() = default;
        Decomposition2D(const void * persistent);
        virtual ~Decomposition2D() = default;


        virtual void execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) override;
        virtual void setData(const void*)  override;

    private:
        void getDecompPolygon(Decomposition2DData* decomp_data,const std::vector<std::pair<size_t,size_t>>& decomp_edges);
        void getDecompCountours(Decomposition2DData* decomp_data,const std::vector<std::list<std::pair<size_t,size_t>>>& contours);
         void getDecompCountours(Decomposition2DData* decomp_data,const std::list<std::list<std::pair<size_t,size_t>>>& contours);
    private:

        std::unique_ptr<Skeleton2D> m_skeleton;
    };
    
    
    
}

#endif
