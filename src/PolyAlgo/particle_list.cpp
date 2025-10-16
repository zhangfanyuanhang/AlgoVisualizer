
#include "PolyAlgo/particle_list.h"

namespace polyalgo{

    ParticleList::ParticleList(openvdb::Real rScale, openvdb::Real vScale)
            : mRadiusScale(rScale), mVelocityScale(vScale) {}
        void ParticleList::add(const openvdb::Vec3R &p, const openvdb::Real &r,
                const openvdb::Vec3R &v)
        {
            MyParticle pa;
            pa.p = p;
            pa.r = r;
            pa.v = v;
            mParticleList.push_back(pa);
        }
        /// @return coordinate bbox in the space of the specified transfrom
        openvdb::CoordBBox ParticleList::getBBox(const openvdb::GridBase& grid) {
            openvdb::CoordBBox bbox;
            openvdb::Coord &min= bbox.min(), &max = bbox.max();
            openvdb::Vec3R pos;
            openvdb::Real rad, invDx = 1/grid.voxelSize()[0];
            for (size_t n=0, e=this->size(); n<e; ++n) {
                this->getPosRad(n, pos, rad);
                const openvdb::Vec3d xyz = grid.worldToIndex(pos);
                const openvdb::Real   r  = rad * invDx;
                for (int i=0; i<3; ++i) {
                    min[i] = openvdb::math::Min(min[i], openvdb::math::Floor(xyz[i] - r));
                    max[i] = openvdb::math::Max(max[i], openvdb::math::Ceil( xyz[i] + r));
                }
            }
            return bbox;
        }
        //typedef int AttributeType;
        // The methods below are only required for the unit-tests
        openvdb::Vec3R ParticleList::pos(int n)   const {return mParticleList[n].p;}
        openvdb::Vec3R ParticleList::vel(int n)   const {return mVelocityScale*mParticleList[n].v;}
        openvdb::Real ParticleList::radius(int n) const {return mRadiusScale*mParticleList[n].r;}

        //////////////////////////////////////////////////////////////////////////////
        /// The methods below are the only ones required by tools::ParticleToLevelSet
        /// @note We return by value since the radius and velocities are modified
        /// by the scaling factors! Also these methods are all assumed to
        /// be thread-safe.

        /// Return the total number of particles in list.
        ///  Always required!
        size_t ParticleList::size() const { return mParticleList.size(); }

        /// Get the world space position of n'th particle.
        /// Required by ParticledToLevelSet::rasterizeSphere(*this,radius).
        void ParticleList::getPos(size_t n,  openvdb::Vec3R&pos) const { pos = mParticleList[n].p; }


        void ParticleList::getPosRad(size_t n,  openvdb::Vec3R& pos, openvdb::Real& rad) const {
            pos = mParticleList[n].p;
            rad = mRadiusScale*mParticleList[n].r;
        }
        void ParticleList::getPosRadVel(size_t n,  openvdb::Vec3R& pos, openvdb::Real& rad, openvdb::Vec3R& vel) const {
            pos = mParticleList[n].p;
            rad = mRadiusScale*mParticleList[n].r;
            vel = mVelocityScale*mParticleList[n].v;
        }
        // The method below is only required for attribute transfer
        void ParticleList::getAtt(size_t n, openvdb::Index32& att) const { att = openvdb::Index32(n); }

}