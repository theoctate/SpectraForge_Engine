#include <iostream>
using namespace std;

int main()
{
    int farenehit;
    cout << "Enter ur temp:" << endl;
    cin >> farenehit;

    double celcius = (farenehit - 32) / 1.8;
    cout << "The temp in celcius is: " << celcius << endl;
    return 0;
}