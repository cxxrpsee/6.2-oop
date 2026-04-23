#include "Polinom.h"
#include <iostream>
#include <exception>

using namespace std;

int main()
{
    try
    {
        cout << "p1:" << endl;
        cout << "Enter number of coefficients and coefficients from x^0 to x^n:" << endl;
        Polinom p1;
        cin >> p1;
        cout << "p1 = " << p1 << endl;

        cout << endl;

        cout << "p2:" << endl;
        cout << "Enter number of coefficients and coefficients from x^0 to x^n:" << endl;
        Polinom p2;
        cin >> p2;
        cout << "p2 = " << p2 << endl;

        cout << endl;

        Polinom p3(p1);
        cout << "Copy constructor p3 = " << p3 << endl;

        Polinom p4("1 2 3 4");
        cout << "String constructor p4 = " << p4 << endl;

        double arr[] = { 5, 6, 7 };
        Polinom p5(arr, arr + 2);
        cout << "Iterator constructor p5 = " << p5 << endl;

        cout << endl;

        Polinom sum = p1 + p2;
        cout << "p1 + p2 = " << sum << endl;

        Polinom dif = p1 - p2;
        cout << "p1 - p2 = " << dif << endl;

        Polinom mul = p1 * p2;
        cout << "p1 * p2 = " << mul << endl;

        cout << endl;

        Polinom t1 = p1;
        t1 += p2;
        cout << "p1 += p2 -> " << t1 << endl;

        Polinom t2 = p1;
        t2 -= p2;
        cout << "p1 -= p2 -> " << t2 << endl;

        Polinom t3 = p1;
        t3 *= p2;
        cout << "p1 *= p2 -> " << t3 << endl;

        cout << endl;

        double x;
        cout << "Enter x: ";
        cin >> x;
        cout << "p1(" << x << ") = " << p1.Value(x) << endl;

        Polinom der = p1.Derivative();
        cout << "Derivative of p1 = " << der << endl;

        Polinom integ = p1.Integral();
        cout << "Integral of p1 = " << integ << " + C" << endl;

        cout << endl;

        cout << "Before push_back: p1 = " << p1 << endl;
        p1.push_back(10.0);
        cout << "After push_back(10): p1 = " << p1 << endl;

        p1.pop_back();
        cout << "After pop_back(): p1 = " << p1 << endl;

        cout << endl;

        char* s = (char*)p1;
        cout << "String form: " << s << endl;
        delete[] s;

        double d = (double)p1;
        cout << "Double form = " << d << endl;

        cout << endl;

        try
        {
            cout << p1[100] << endl;
        }
        catch (out_of_range& e)
        {
            cout << "Index error: " << e.what() << endl;
        }
    }
    catch (bad_alloc&)
    {
        cout << "Memory allocation error!" << endl;
    }
    catch (invalid_argument& e)
    {
        cout << "Invalid argument: " << e.what() << endl;
    }
    catch (out_of_range& e)
    {
        cout << "Range error: " << e.what() << endl;
    }
    catch (exception& e)
    {
        cout << "Standard exception: " << e.what() << endl;
    }

    cin.get();
    cin.get();
    return 0;
}