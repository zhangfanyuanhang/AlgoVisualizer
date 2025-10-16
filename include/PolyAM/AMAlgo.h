# pragma once

#ifndef POLYAM_AMALGO_H
#define POLYAM_AMALGO_H

#include <string>
#include <memory>
#include "PolyCore/poly_core.h"
#include "PolyGUI/algo_gui.h"

namespace polyam
{
    class AMAlgo
    {
    public:
        AMAlgo() = default;
        virtual ~AMAlgo() = default;
        virtual void draw() = 0;
        virtual void show(bool isShow,int index=-1) = 0;
        virtual void run() = 0;
        virtual ALGO_TYPE getType() const = 0;

    protected:
        std::unique_ptr<polygui::AlgoGui> m_gui;
    };
}   



#endif
