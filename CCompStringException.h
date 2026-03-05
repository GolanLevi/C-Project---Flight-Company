#pragma once
#include <iostream>
#include <string>
#include "CFlightCompException.h"

using namespace std;

class CCompStringException : public CFlightCompException {
    string message;

public:
    CCompStringException(const string& msg) : message(msg) {}

    void show() const override {
        cout << "String exception:" << message << endl;
    }
};