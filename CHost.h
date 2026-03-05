#pragma once
#include <string>
#include <iostream>
#include "CCrewMember.h"

using namespace std;

class CHost : public CCrewMember {
public:
    enum HostType { eRegular, eSuper, eCalcelan};

private:
    HostType hostType;

public:
    CHost() = delete;
    CHost(const  string& employeeName, HostType type);     
    CHost(const CHost& other);
    CHost& operator=(const CHost& other);

    HostType getHostType() const;

    void setHostType(HostType type);

    bool operator==(const CCrewMember& other) const override;

    void receiveHolidayGift() const override;
    void receiveNewUniform() const override;
    void takeOff(int flightMinutes) override;
    void Print() const override;


    CHost* clone() const override;

    ~CHost() = default;
};
