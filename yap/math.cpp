#include<iostream>
#include<cmath>
using namespace std;

int main()
{
    cout<< "Enter ur radius:" <<endl;
    double radius;
    cin>> radius;
    const double pi = 3.14159;
    double area = pi * pow(radius, 2);
    cout << area << endl;
    return 0;
}