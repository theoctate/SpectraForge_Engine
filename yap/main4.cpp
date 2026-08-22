#include<iostream>
using namespace std;

int main()
{
    int x = 42;
    int* ptr = &x;
    *ptr = 0;
    float y = 3.14f;
    float* ptr= &y;
    *ptr = 0.0f;
    cout << "Value of x: " << x << endl;
    cout << "Value of y: " << y << endl;
    return 0;

}