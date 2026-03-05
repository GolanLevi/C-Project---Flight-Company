#pragma once
#include <string>
#include <iostream>


using namespace std;


class CAddress
{
private:
	string  cityName;
	string  streetName;
	int		houseNum;

public:
	CAddress(int houseNum = 0, const string& cityName = "Tel Aviv", const string& streetName = "");
	CAddress(const CAddress& other);
	CAddress() = delete;

	CAddress& operator=(const CAddress& other);


	string  getCityName() const;
	string  getStreetName() const;
	int		getHouseNum() const;

	void setCityName(const string& cityName);
	void setStreetName(const string& streetName);
	void setHouseNum(int houseNum);

	void	print() const;
	void	UpdateAddress(string cityName, string streetName, int houseNum);

	string GetCurrentAddress() const;

	friend ostream& operator<<(ostream& os, const CAddress& address);
	friend istream& operator>>(istream& is, CAddress& address);

	bool operator==(const CAddress& other) const;
	bool operator!=(const CAddress& other) const;

	~CAddress();
};

