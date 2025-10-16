#pragma once
#ifndef POLY_ALGO_H
#define POLY_ALGO_H



#pragma once
#ifdef _WIN32
  #ifdef POLYALGO_EXPORTS
    #define POLYALGO_API __declspec(dllexport)
  #else
    #define POLYALGO_API __declspec(dllimport)
  #endif
#else
  #define POLYALGO_API
#endif


// End of namespace polyalgo
#endif // POLY_ALGO_H