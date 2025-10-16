#pragma once

#ifndef POLYALGO_PARTICLE_LIST_H
#define POLYALGO_PARTICLE_LIST_H

#include "openvdb/openvdb.h"

namespace polyalgo{

    class ParticleList
    {
    protected:
        struct MyParticle {
            openvdb::Vec3R p, v;
            openvdb::Real  r;
        };
        openvdb::Real           mRadiusScale;
        openvdb::Real           mVelocityScale;
        std::vector<MyParticle> mParticleList;
    public:

        typedef openvdb::Vec3R  PosType;

        ParticleList(openvdb::Real rScale=1, openvdb::Real vScale=1);
        void add(const openvdb::Vec3R &p, const openvdb::Real &r,
                const openvdb::Vec3R &v=openvdb::Vec3R(0,0,0));
        
        /// @return coordinate bbox in the space of the specified transfrom
        openvdb::CoordBBox getBBox(const openvdb::GridBase& grid) ;
        //typedef int AttributeType;
        // The methods below are only required for the unit-tests
        openvdb::Vec3R pos(int n)   const ;
        openvdb::Vec3R vel(int n)   const ;
        openvdb::Real radius(int n) const ;

        //////////////////////////////////////////////////////////////////////////////
        /// The methods below are the only ones required by tools::ParticleToLevelSet
        /// @note We return by value since the radius and velocities are modified
        /// by the scaling factors! Also these methods are all assumed to
        /// be thread-safe.

        /// Return the total number of particles in list.
        ///  Always required!
        size_t size() const ;

        /// Get the world space position of n'th particle.
        /// Required by ParticledToLevelSet::rasterizeSphere(*this,radius).
        void getPos(size_t n,  openvdb::Vec3R&pos) const ;


        void getPosRad(size_t n,  openvdb::Vec3R& pos, openvdb::Real& rad) const ;
        void getPosRadVel(size_t n,  openvdb::Vec3R& pos, openvdb::Real& rad, openvdb::Vec3R& vel) const ;
        // The method below is only required for attribute transfer
        void getAtt(size_t n, openvdb::Index32& att) const ;
    };
}

#endif
