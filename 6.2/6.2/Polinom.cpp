#include "Polinom.h"

using namespace std;

Polinom::Polinom(const size_type n)
{
    Count = (UINT)n;
    size_array = Count;

    if (Count == 0)
    {
        data = 0;
    }
    else
    {
        data = new value_type[Count];
        for (UINT i = 0; i < Count; i++)
            data[i] = 0.0;
    }
}

Polinom::Polinom(const iterator first, const iterator last)
{
    if (first == 0 || last == 0 || first > last)
        throw invalid_argument("Invalid iterator range!");

    Count = (UINT)(last - first + 1);
    size_array = Count;
    data = new value_type[Count];

    for (UINT i = 0; i < Count; i++)
        data[i] = first[i];

    normalize();
}

Polinom::Polinom(const Polinom& other)
{
    Count = other.Count;
    size_array = other.size_array;

    if (Count == 0)
    {
        data = 0;
    }
    else
    {
        data = new value_type[Count];
        for (UINT i = 0; i < Count; i++)
            data[i] = other.data[i];
    }
}

Polinom::UINT Polinom::countNumbersInString(const char* str)
{
    if (str == 0)
        return 0;

    UINT count = 0;
    const char* p = str;
    char* endPtr = 0;

    while (*p != '\0')
    {
        while (*p == ' ' || *p == '\t' || *p == '\n' || *p == ',')
            p++;

        if (*p == '\0')
            break;

        double value = strtod(p, &endPtr);
        (void)value;

        if (p == endPtr)
            throw invalid_argument("Invalid string format!");

        count++;
        p = endPtr;
    }

    return count;
}

void Polinom::parseStringToArray(const char* str, value_type* arr, UINT count)
{
    const char* p = str;
    char* endPtr = 0;

    for (UINT i = 0; i < count; i++)
    {
        while (*p == ' ' || *p == '\t' || *p == '\n' || *p == ',')
            p++;

        arr[i] = strtod(p, &endPtr);

        if (p == endPtr)
            throw invalid_argument("Invalid string format!");

        p = endPtr;
    }
}

Polinom::Polinom(const char* str)
{
    if (str == 0)
        throw invalid_argument("Null string!");

    UINT cnt = countNumbersInString(str);
    Count = cnt;
    size_array = Count;

    if (Count == 0)
    {
        data = 0;
    }
    else
    {
        data = new value_type[Count];
        parseStringToArray(str, data, Count);
        normalize();
    }
}

Polinom::~Polinom()
{
    delete[] data;
    data = 0;
    Count = 0;
    size_array = 0;
}

void Polinom::resize(UINT newSize)
{
    value_type* new_data = 0;

    if (newSize > 0)
    {
        new_data = new value_type[newSize];

        for (UINT i = 0; i < newSize; i++)
            new_data[i] = 0.0;

        UINT limit = (Count < newSize) ? Count : newSize;

        for (UINT i = 0; i < limit; i++)
            new_data[i] = data[i];
    }

    delete[] data;
    data = new_data;
    Count = newSize;
    size_array = newSize;
}

Polinom& Polinom::operator=(const Polinom& rhs)
{
    if (this != &rhs)
    {
        value_type* new_data = 0;

        if (rhs.Count > 0)
        {
            new_data = new value_type[rhs.Count];
            for (UINT i = 0; i < rhs.Count; i++)
                new_data[i] = rhs.data[i];
        }

        delete[] data;
        data = new_data;
        Count = rhs.Count;
        size_array = rhs.size_array;
    }

    return *this;
}

Polinom::reference Polinom::operator[](UINT index)
{
    if (index >= Count)
        throw out_of_range("Index out of range!");

    return data[index];
}

Polinom::const_reference Polinom::operator[](UINT index) const
{
    if (index >= Count)
        throw out_of_range("Index out of range!");

    return data[index];
}

Polinom::UINT Polinom::size() const
{
    return Count;
}

Polinom::UINT Polinom::degree() const
{
    if (Count == 0)
        throw out_of_range("Polynomial is empty!");

    return Count - 1;
}

void Polinom::push_back(value_type value)
{
    resize(Count + 1);
    data[Count - 1] = value;
    normalize();
}

void Polinom::pop_back()
{
    if (Count == 0)
        throw out_of_range("Polynomial is empty!");

    resize(Count - 1);
    normalize();
}

void Polinom::normalize()
{
    while (Count > 0 && fabs(data[Count - 1]) < 1e-12)
        Count--;

    if (Count == 0)
    {
        delete[] data;
        data = 0;
        size_array = 0;
    }
    else if (Count < size_array)
    {
        value_type* new_data = new value_type[Count];

        for (UINT i = 0; i < Count; i++)
            new_data[i] = data[i];

        delete[] data;
        data = new_data;
        size_array = Count;
    }
}

double Polinom::Value(double x) const
{
    double result = 0.0;
    double power = 1.0;

    for (UINT i = 0; i < Count; i++)
    {
        result += data[i] * power;
        power *= x;
    }

    return result;
}

Polinom Polinom::Derivative() const
{
    if (Count == 0 || Count == 1)
    {
        Polinom d;
        return d;
    }

    Polinom d(Count - 1);

    for (UINT i = 1; i < Count; i++)
        d.data[i - 1] = data[i] * i;

    d.normalize();
    return d;
}

Polinom Polinom::Integral() const
{
    Polinom integ(Count + 1);
    integ.data[0] = 0.0;

    for (UINT i = 0; i < Count; i++)
        integ.data[i + 1] = data[i] / (i + 1);

    return integ;
}

Polinom::operator char* () const
{
    if (Count == 0)
    {
        char* s = new char[2];
        strcpy_s(s, 2, "0");
        return s;
    }

    UINT bufSize = Count * 64 + 64;
    char* result = new char[bufSize];
    result[0] = '\0';

    bool firstTerm = true;
    char temp[128];

    for (int i = (int)Count - 1; i >= 0; i--)
    {
        double c = data[i];

        if (fabs(c) < 1e-12)
            continue;

        if (!firstTerm)
        {
            if (c >= 0)
                strcat_s(result, bufSize, " + ");
            else
                strcat_s(result, bufSize, " - ");
        }
        else
        {
            if (c < 0)
                strcat_s(result, bufSize, "-");
        }

        double absC = fabs(c);

        if (i == 0)
        {
            sprintf_s(temp, sizeof(temp), "%.2lf", absC);
            strcat_s(result, bufSize, temp);
        }
        else if (i == 1)
        {
            if (fabs(absC - 1.0) > 1e-12)
            {
                sprintf_s(temp, sizeof(temp), "%.2lf", absC);
                strcat_s(result, bufSize, temp);
            }
            strcat_s(result, bufSize, "x");
        }
        else
        {
            if (fabs(absC - 1.0) > 1e-12)
            {
                sprintf_s(temp, sizeof(temp), "%.2lf", absC);
                strcat_s(result, bufSize, temp);
            }
            sprintf_s(temp, sizeof(temp), "x^%d", i);
            strcat_s(result, bufSize, temp);
        }

        firstTerm = false;
    }

    if (firstTerm)
        strcpy_s(result, bufSize, "0");

    return result;
}

Polinom::operator double() const
{
    return Value(1.0);
}

Polinom operator+(const Polinom& a, const Polinom& b)
{
    Polinom::UINT maxCount = (a.Count > b.Count) ? a.Count : b.Count;
    Polinom res(maxCount);

    for (Polinom::UINT i = 0; i < maxCount; i++)
    {
        double av = (i < a.Count) ? a.data[i] : 0.0;
        double bv = (i < b.Count) ? b.data[i] : 0.0;
        res.data[i] = av + bv;
    }

    res.normalize();
    return res;
}

Polinom operator-(const Polinom& a, const Polinom& b)
{
    Polinom::UINT maxCount = (a.Count > b.Count) ? a.Count : b.Count;
    Polinom res(maxCount);

    for (Polinom::UINT i = 0; i < maxCount; i++)
    {
        double av = (i < a.Count) ? a.data[i] : 0.0;
        double bv = (i < b.Count) ? b.data[i] : 0.0;
        res.data[i] = av - bv;
    }

    res.normalize();
    return res;
}

Polinom operator*(const Polinom& a, const Polinom& b)
{
    if (a.Count == 0 || b.Count == 0)
    {
        Polinom res;
        return res;
    }

    Polinom res(a.Count + b.Count - 1);

    for (Polinom::UINT i = 0; i < res.Count; i++)
        res.data[i] = 0.0;

    for (Polinom::UINT i = 0; i < a.Count; i++)
        for (Polinom::UINT j = 0; j < b.Count; j++)
            res.data[i + j] += a.data[i] * b.data[j];

    res.normalize();
    return res;
}

Polinom& operator+=(Polinom& a, const Polinom& b)
{
    a = a + b;
    return a;
}

Polinom& operator-=(Polinom& a, const Polinom& b)
{
    a = a - b;
    return a;
}

Polinom& operator*=(Polinom& a, const Polinom& b)
{
    a = a * b;
    return a;
}

ostream& operator<<(ostream& out, const Polinom& p)
{
    char* s = (char*)p;
    out << s;
    delete[] s;
    return out;
}

istream& operator>>(istream& in, Polinom& p)
{
    Polinom::UINT n;
    in >> n;

    Polinom temp(n);

    for (Polinom::UINT i = 0; i < n; i++)
        in >> temp.data[i];

    temp.normalize();
    p = temp;

    return in;
}