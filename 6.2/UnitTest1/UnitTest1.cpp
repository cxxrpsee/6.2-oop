#include "../6.2/Polinom.h"
#include <cassert>
#include <cmath>
#include <iostream>

using namespace std;

void TestValue()
{
    Polinom p(3);
    p[0] = 1;
    p[1] = 2;
    p[2] = 3;

    double result = p.Value(2.0);
    double expected = 17.0;

    assert(fabs(result - expected) < 1e-9);
    cout << "TestValue passed!" << endl;
}

int main()
{
    TestValue();
    return 0;
}