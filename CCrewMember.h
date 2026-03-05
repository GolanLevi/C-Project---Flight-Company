#pragma once
#include <string>
#include <iostream>
#include "CAddress.h"

using namespace std;

class CCrewMember
{
protected:
	string     employeeName;
	CAddress   employeeAdd;
	int		   airTime;

public:
	CCrewMember(const string& employeeName, const CAddress employeeAdd, int airTime = 0);
	CCrewMember(const CCrewMember& other);
	CCrewMember() = delete;

	virtual CCrewMember* clone() const = 0;
	CCrewMember& operator=(const CCrewMember& other);

	string   getEmployeeName() const;
	CAddress getEmployeeAdd() const;
	int      getAirTime() const;

	void setEmployeeName(const string& employeeName);
	void setEmployeeAdd(const CAddress& employeeAdd);

	bool         operator+=(int addMinutes);
	virtual bool operator==(const CCrewMember& other) const = 0;
	bool         operator!=(const CCrewMember& other) const;

	friend ostream& operator<<(ostream& os, const CCrewMember& cMember);
	friend istream& operator>>(istream& is, CCrewMember& cMember);

	virtual void Print() const = 0;
	virtual void SaveToFile(std::ofstream& file) const;

	virtual void receiveHolidayGift() const = 0;   
	virtual void receiveNewUniform() const = 0;    
	virtual void takeOff(int flightMinutes) = 0;

	virtual ~CCrewMember();
};

