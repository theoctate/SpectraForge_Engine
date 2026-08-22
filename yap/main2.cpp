#include <iostream>
using namespace std;

int main()
{
    double sales = 95000;
    cout << sales << endl;

    double statetax = sales * .04;
    cout << statetax << endl;

    double countrytax = sales * .02;
    cout << countrytax << endl;

    double totaltax = statetax + countrytax;
    cout << totaltax << endl;

    return 0;
}