#pragma once
#include <iostream>
#include <string>

using namespace std;

    class CFlightCompException {
    public:
        virtual void show() const = 0;  
        virtual ~CFlightCompException() = default;
    };



   


