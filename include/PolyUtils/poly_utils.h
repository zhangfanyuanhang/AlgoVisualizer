#pragma once

#ifndef POLYUTILS_POLY_UTILS_H
#define POLYUTILS_POLY_UTILS_H

#include <string>
#include <iostream>
#include <iomanip>
#include <sstream>

namespace polyutils
{
    int getMaxBitsNum(int num);
    std::string formatInteger(int num, int width);
    std::string formatFloat(float num,int width);
}


#endif
