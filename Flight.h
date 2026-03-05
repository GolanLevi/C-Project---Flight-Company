#pragma once

#include "CFlightInfo.h"
#include "CPlane.h"
#include "CCrewMember.h"
#include <iostream>

using namespace std;

const int MAX_CREW = 10;

class Flight {
private:
    CFlightInfo  flightInfo;
    CPlane*      plane;
    CCrewMember* crew[MAX_CREW];
    int          crewCount;

public:

    Flight(const CFlightInfo& flightInfo, CPlane* plane = nullptr);
    Flight(const string& dest, int flightNum, int minutes, int distance);
    Flight(const Flight& other);
    Flight() = delete;

    Flight& operator=(const Flight& other);

    const CFlightInfo& getFlightInfo() const;

    CPlane* getPlane() const;

    void setPlane(CPlane* newPlane);

    bool TakeOff();

    Flight& operator+(const CCrewMember& crewMember);

    bool operator==(const Flight& other) const;

    friend ostream& operator<<(ostream& os, const Flight& flight);

    ~Flight();
};


