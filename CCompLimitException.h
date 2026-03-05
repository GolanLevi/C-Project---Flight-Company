#pragma once
#include <iostream>
#include <string>
#include "CFlightCompException.h"

using namespace std;

class CCompLimitException : public CFlightCompException {
    int limit;

public:
    CCompLimitException(int limitVal) : limit(limitVal) {}

    void show() const override {
        cout << "Quantity Exceeded: Exceeded the permitted limit of" << limit << endl;
    }
};