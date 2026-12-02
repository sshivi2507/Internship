#include <iostream>
#include "calculator.h"
#include<limits>

using namespace std;

int main()
{
    double a,b;

    cout<<"Enter first number: ";
    while (!(cin >> a))
    {
    cout << "Invalid input! Please enter a valid number: ";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }  

    cout<<"Enter second number: ";
     while (!(cin >> b))
    {
    cout << "Invalid input! Please enter a valid number: ";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }  

    cout<<"Addition: "<<add(a,b)<<endl;
    cout<<"Subtraction: "<<subtract(a,b)<<endl;
    cout<<"Multiplication: "<<multiply(a,b)<<endl;
    cout<<"Division: "<<divide(a,b)<<endl;

    return 0;
}