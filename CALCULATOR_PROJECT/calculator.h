#ifndef CALCULATOR_H
#define CALCULATOR_H

#ifdef BUILD_DLL
#define DLL_EXPORT __declspec(dllexport)
#else
#define DLL_EXPORT __declspec(dllimport)
#endif

DLL_EXPORT double add(double a, double b);
DLL_EXPORT double subtract(double a, double b);
DLL_EXPORT double multiply(double a, double b);
DLL_EXPORT double divide(double a, double b);
#endif