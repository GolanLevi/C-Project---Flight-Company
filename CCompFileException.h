#pragma once
#include <iostream>
#include <string>
#include "CFlightCompException.h"

using namespace std;

class CCompFileException : public CFlightCompException {
    string filename;

public:
    CCompFileException(const string& file) : filename(file) {}

    void show() const override {
        cout << "File exception: problem handling the file" << filename << endl;
    }
};

