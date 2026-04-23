#pragma once
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <stdexcept>
#include <exception>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <cstdio>

using namespace std;

class Polinom
{
public:
    typedef unsigned int UINT;
    typedef double value_type;
    typedef value_type* iterator;
    typedef const value_type* const_iterator;
    typedef value_type& reference;
    typedef const value_type& const_reference;
    typedef size_t size_type;
    typedef value_type* TArray;

private:
    static const size_type minsize = 0;
    UINT size_array;
    value_type* data;
    UINT Count;

private:
    void normalize();
    void resize(UINT newSize);
    static UINT countNumbersInString(const char* str);
    static void parseStringToArray(const char* str, value_type* arr, UINT count);

public:
    Polinom(const size_type n = minsize);
    Polinom(const iterator first, const iterator last);
    Polinom(const Polinom& other);
    Polinom(const char* str);
    ~Polinom();

    Polinom& operator=(const Polinom& rhs);

    reference operator[](UINT index);
    const_reference operator[](UINT index) const;

    UINT size() const;
    UINT degree() const;

    iterator begin() { return data; }
    const_iterator begin() const { return data; }
    iterator end() { return data + Count; }
    const_iterator end() const { return data + Count; }

    void push_back(value_type value);
    void pop_back();

    double Value(double x) const;
    Polinom Derivative() const;
    Polinom Integral() const;
    operator char* () const;
    operator double() const;

    friend Polinom operator+(const Polinom& a, const Polinom& b);
    friend Polinom operator-(const Polinom& a, const Polinom& b);
    friend Polinom operator*(const Polinom& a, const Polinom& b);

    friend Polinom& operator+=(Polinom& a, const Polinom& b);
    friend Polinom& operator-=(Polinom& a, const Polinom& b);
    friend Polinom& operator*=(Polinom& a, const Polinom& b);

    friend ostream& operator<<(ostream& out, const Polinom& p);
    friend istream& operator>>(istream& in, Polinom& p);
};