#include "CCrewMember.h"
#include <iostream>
#include <fstream>
#include "CAddress.h"
#include "CCompStringException.h"

CCrewMember::CCrewMember(const string& employeeName, const CAddress employeeAdd, int airTime)
    : employeeName(employeeName), employeeAdd(employeeAdd), airTime(airTime) {}

CCrewMember::CCrewMember(const CCrewMember& other)
    : employeeName(other.employeeName), employeeAdd(other.employeeAdd), airTime(other.airTime) {}

CCrewMember& CCrewMember::operator=(const CCrewMember& other) {
    if (this != &other) {
        employeeName = other.employeeName;
        employeeAdd = other.employeeAdd;
        airTime = other.airTime;
    }
    return *this;
}

string CCrewMember::getEmployeeName() const
{
    return employeeName;
}

CAddress CCrewMember::getEmployeeAdd() const
{
    return this->employeeAdd;
}

int CCrewMember::getAirTime() const
{
    return this->airTime;
}


void CCrewMember::setEmployeeName(const string& employeeName)
{
    this->employeeName = employeeName;
}

void CCrewMember::setEmployeeAdd(const CAddress& employeeAdd)
{
    this->employeeAdd = employeeAdd;
}

bool CCrewMember::operator+=(int addMinutes) {
    if (addMinutes <= 0) {
        throw CCompStringException("Incorrect time addition.");
    }
    if (airTime + addMinutes > 1000) {
        throw CCompStringException("Airtime is maxed out.");
    }
    airTime += addMinutes;
    return true;
}

bool CCrewMember::operator==(const CCrewMember& other) const {
    return employeeName == other.employeeName;
}

bool CCrewMember::operator!=(const CCrewMember& other) const {
    return !(*this == other);
}

void CCrewMember::SaveToFile(ofstream& file) const {
    file << employeeName << " " << airTime << endl;
}

ostream& operator<<(ostream& os, const CCrewMember& cMember) {
    os << "Employee name -->> " << cMember.employeeName <<
        "\n" << "Employee address -->> " << cMember.employeeAdd.GetCurrentAddress() <<
        "\n" << "Air time -->> " << cMember.airTime << " minutes";
    return os;
}

istream& operator>>(istream& is, CCrewMember& cMember) {
    cout << "Enter employee name -->> ";
    is >> cMember.employeeName;
    cout << "Enter employee address -->> ";
    is >> cMember.employeeAdd;
    cout << "Enter air time -->> ";
    is >> cMember.airTime;
    return is;
}

CCrewMember::~CCrewMember(){}

