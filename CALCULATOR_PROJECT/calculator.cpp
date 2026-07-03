#define BUILD_DLL
#include <iostream>
#include "calculator.h"

using namespace std;

double add(double a, double b)
{
    return a + b;
}

double subtract(double a, double b)
{
    return a - b;
}

double multiply(double a, double b)
{
    return a * b;
}

double divide(double a, double b)
{
    if (b == 0)
    {
        cout << "Error: Division by zero is not allowed." << endl;
        return 0;
    }

    return a / b;
}