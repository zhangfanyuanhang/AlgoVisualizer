
#pragma once

#ifndef POLYCORE_POLY_GEOM_H
#define POLYCORE_POLY_GEOM_H

#include <string>
#include "polyscope/polyscope.h"

namespace polycore {

    class PolyGeom
    {   
        protected:
            // Protected constructor to allow derived classes to initialize the name
            PolyGeom()=default;
            PolyGeom(const std::string& name);
        public:
            virtual ~PolyGeom() = default;

            virtual void setEnabled(bool enable);
            virtual bool isEnabled();
            virtual void registerGeom(const std::string& name) = 0;
            virtual void remove();
            const std::string& getName() const {return m_name;}

            virtual void updateVertices() = 0;
        protected:
            std::string m_name;  // Geometry name
            polyscope::Structure* m_structure = nullptr;

    };    

}  // namespace polycore


#endif // POLYCORE_POLY_GEOM_H