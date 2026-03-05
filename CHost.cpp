#include "CHost.h"
#include <iostream>

CHost::CHost(const  string& employeeName, HostType type)
    : CCrewMember(employeeName, 0), hostType(type) {}

CHost::CHost(const CHost& other)
    : CCrewMember(other), hostType(other.hostType) {}

CHost& CHost::operator=(const CHost& other) {
    if (this == &other) return *this;
    CCrewMember::operator=(other);
    hostType = other.hostType;
    return *this;
}

CHost* CHost::clone() const {
    return new CHost(*this); 
}

CHost::HostType CHost::getHostType() const {
    return this->hostType;
}

void CHost::setHostType(HostType hostType) {
    this->hostType = hostType;
}

bool CHost::operator==(const CCrewMember& other) const {
    const CHost* otherHost = dynamic_cast<const CHost*>(&other);
    if (!otherHost) return false;

    return employeeName == otherHost->employeeName;
}

void CHost::receiveHolidayGift() const {
     cout << employeeName << " thanking the company for receiving the holiday gift. I wasn’t expecting it!" <<  endl;
}

void CHost::receiveNewUniform() const {
     cout << "I think the new uniform is very nice!" << endl;
}

void CHost::takeOff(int flightMinutes) {
    airTime += flightMinutes;
}

void CHost::Print() const
{
    cout << "Host -->> " << employeeName
        << "\nAir Minutes -->> " << airTime;

    switch (hostType) {
    case eRegular:
        cout << "\nType -->> Regular";
        break;
    case eSuper:
        cout << "\nType -->> Super";
        break;
    case eCalcelan:
        cout << "\nType -->> Calcelan";
        break;
    }

    cout << endl;
}
