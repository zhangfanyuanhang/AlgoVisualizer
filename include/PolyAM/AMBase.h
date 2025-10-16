#pragma once

#ifndef POLYAM_AMBASE_H
#define POLYAM_AMBASE_H

#include <map>
#include <string>
#include <vector>

namespace polyam {
    class AMBase  {
    protected:
        AMBase() = default;
        virtual ~AMBase() = default;   
    public:
        virtual inline const std::string& getName()const = 0;
        virtual inline bool draw()const = 0;
        virtual inline void show(bool isShow) = 0;
    protected:
        bool m_show = false;
    };
}  // namespace polycore

#endif // AM_LAYER_H