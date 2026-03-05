#pragma once
#include <string>
#include <iostream>

using namespace std;


class CPlane
{
protected:
	int			id;
	string		model;
	int			numOfChairs;
	static int  nextId;

public:
	CPlane(int numOfChairs, const string& model);
	CPlane(const CPlane& other);
	CPlane& operator=(const CPlane& other);
	CPlane() = delete;

	int		getId() const;
	string  getModel() const;
	int		getNumOfChairs() const;

	virtual void takeOff(int flightMinutes);  
	virtual void SaveToFile(ofstream& file) const;

	virtual CPlane* clone() const;

	static void SaveLastIdToFile(ofstream& file);
	static void LoadLastIdFromFile(ifstream& file);

	bool operator==(const CPlane& other) const;

	CPlane& operator++();    // Prefix
	CPlane operator++(int);  // Postfix

	friend ostream& operator<<(ostream& os, const CPlane& plane);

	virtual ~CPlane();
};

