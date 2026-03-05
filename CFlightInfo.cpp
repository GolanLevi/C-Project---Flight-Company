#include "CFlightInfo.h"
#include "CCompStringException.h"
#include <iostream>

CFlightInfo::CFlightInfo(const string& dest, int flightNum, int minutes, int distance)
	: flightNum(flightNum), dest(dest), minutes(minutes), distance(distance) {
		if (dest.length() > 20) {
			throw CCompStringException("The destination name is too long.");
		}
		if (flightNum < 0 || minutes < 0 || distance < 0) {
			throw CCompStringException("Invalid flight data.");
		}
	
}


CFlightInfo::CFlightInfo(const CFlightInfo& other)
	: flightNum(other.flightNum), dest(other.dest), minutes(other.minutes), distance(other.distance) {}

CFlightInfo& CFlightInfo::operator=(const CFlightInfo& other) {
	if (this != &other) {
		this->flightNum = other.flightNum;
		this->dest = other.dest;
		this->minutes = other.minutes;
		this->distance = other.distance;
	}
	return *this;
}

int CFlightInfo::getFlightNum() const
{
	return this->flightNum;
}

string CFlightInfo::getDest() const
{
	return this->dest;
}

int CFlightInfo::getFlightTime() const
{
	return this->minutes;
}

int CFlightInfo::getDistance() const
{
	return this->distance;
}

int CFlightInfo::getMinutes() const {
	return this->minutes;
}

void CFlightInfo::setFlightNum(int flightNum)
{
	this->flightNum = flightNum;
}

void CFlightInfo::setDest(const string& dest)
{
	this->dest = dest;
}

void CFlightInfo::setMinutes(int minutes)
{
	this->minutes = minutes;
}

void CFlightInfo::setDistance(int distance)
{
	this->distance = distance;
}

ostream& operator<<(ostream& os, const CFlightInfo& flightInfo) {
	os << "Flight number -->> " << flightInfo.flightNum <<
		"\n" << "Destination -->> " << flightInfo.dest <<
		"\n" << "Flight time in minutes -->> " << flightInfo.minutes <<
		"\n" << "Distance -->> " << flightInfo.distance;
	return os;
}

bool CFlightInfo::operator!=(const CFlightInfo& other) const {
	return (this->flightNum != other.flightNum || this->dest != other.dest ||
		this->minutes != other.minutes || this->distance != other.distance);
}

CFlightInfo::operator int() const {
	return this->minutes;
}

CFlightInfo::~CFlightInfo()
{
}

