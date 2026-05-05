// ============================================================
// FILE     : types.h
// PROJECT  : AeroDeskPlus
// CONTAINS : Custom Exception Class, Template Class (Pair)
// INCLUDE  : #include "types.h"
// ============================================================

#pragma once
#include <iostream>
#include <string>
using namespace std;

// ============================================================
// SECTION 1: CUSTOM EXCEPTION CLASS
// ============================================================
// We make our own exception class instead of using built-in ones
// This is called custom exception handling
class BookingException {
private:
    string message;
public:
    // Constructor stores the error message
    BookingException(string msg) {
        message = msg;
    }
    // Returns the error message
    string getMessage() {
        return message;
    }
};

// ============================================================
// SECTION 2: TEMPLATE CLASS
// ============================================================
// Template means this class can work with ANY data type
// T1 and T2 will be replaced by actual types when we use it
template <typename T1, typename T2>
class Pair {
public:
    T1 first;
    T2 second;

    Pair(T1 f, T2 s) {
        first = f;
        second = s;
    }

    void display() {
        cout << first << " --> " << second << endl;
    }
};
