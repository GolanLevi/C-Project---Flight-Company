#pragma once
#include <string>
#include <iostream>

using namespace std;

class CFlightInfo
{
private:
	int		flightNum;
	string  dest;
	int		minutes;
	int		distance;

public:
	CFlightInfo(const string& dest, int flightNum, int minutes, int distance);
	CFlightInfo(const CFlightInfo& other);
	CFlightInfo& operator=(const CFlightInfo& other);
	CFlightInfo() = delete;

	int		getFlightNum() const;
	string  getDest() const;
	int		getFlightTime() const;
	int		getDistance() const;
	int		getMinutes() const;

	void setFlightNum(int flightNum);
	void setDest(const string& dest);
	void setMinutes(int minutes);
	void setDistance(int distance);

	bool operator!=(const CFlightInfo& other) const;

	friend ostream& operator<<(ostream& os, const CFlightInfo& flightInfo);

	operator int() const;

	~CFlightInfo();

};

