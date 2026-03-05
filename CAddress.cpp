#include "CAddress.h"
#include <iostream>

CAddress::CAddress(int houseNum, const string& cityName, const string& streetName)
    : cityName(cityName), streetName(streetName), houseNum(houseNum) {}

CAddress::CAddress(const CAddress& other)
    : cityName(other.cityName), streetName(other.streetName), houseNum(other.houseNum) {}

CAddress& CAddress::operator=(const CAddress& other) {
    if (this != &other) {
        cityName = other.cityName;
        streetName = other.streetName;
        houseNum = other.houseNum;
    }
    return *this;
}

string CAddress::getCityName() const
{
    return this->cityName;
}

string CAddress::getStreetName() const
{
    return this->streetName;
}

int CAddress::getHouseNum() const
{
    return this->houseNum;
}

void CAddress::setCityName(const string& cityName)
{
    this->cityName = cityName;
}

void CAddress::setStreetName(const string& streetName)
{
    this->streetName = streetName;
}

void CAddress::setHouseNum(int houseNum)
{
    this->houseNum = houseNum;
}

void CAddress::print() const
{
    cout << "City name -->> " << cityName << "\n" << "Street name -->> " << streetName << "\n" << "House number -->> " << houseNum << endl;
}

void CAddress::UpdateAddress(string cityName, string streetName, int houseNum)
{
    setCityName(cityName);
    setStreetName(streetName);
    setHouseNum(houseNum);
}

string CAddress::GetCurrentAddress() const
{
    return to_string(houseNum) + " " + streetName + ", " + cityName;
}

bool CAddress::operator==(const CAddress& other) const
{
    return houseNum == other.houseNum && streetName == other.streetName && cityName == other.cityName;
}

bool CAddress::operator!=(const CAddress& other) const
{
    return !(*this == other);
}

ostream& operator<<(ostream& os, const CAddress& address)
{
    os << address.houseNum << " " << address.streetName << " " << address.cityName;
    return os;
}

istream& operator>>(istream& is, CAddress& address)
{
    is >> address.houseNum >> address.streetName >> address.cityName;

    return is;
}

CAddress::~CAddress(){}


