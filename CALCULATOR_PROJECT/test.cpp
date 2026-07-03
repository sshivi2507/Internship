#include <iostream>
#include <cassert>
#include "calculator.h"

using namespace std;

int main()
{
    assert(add(2, 3) == 5);
    assert(subtract(10, 4) == 6);
    assert(multiply(5, 4) == 20);
    assert(divide(20, 4) == 5);

    cout << "All test cases passed!" << endl;

    return 0;
}