#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main()
{
    srand(time(nullptr));
    int minvalue = 1;
    int maxvalue = 6;
    int number = (rand() % (maxvalue - minvalue + 1)) + minvalue;
    cout << number << endl;
    return 0;
}