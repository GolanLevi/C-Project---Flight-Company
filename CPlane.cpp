#include "CPlane.h"
#include <iostream>
#include <fstream>
#include "CCompStringException.h"

using namespace std;

int CPlane::nextId = 100;

CPlane::CPlane(int numOfChairs, const string& model)
	: id(nextId++), model(model), numOfChairs(numOfChairs) {
	if (numOfChairs <= 0) {
		throw CCompStringException("The number of seats on the plane is invalid");
	}
}

CPlane::CPlane(const CPlane& other)
	: id(other.id), model(other.model), numOfChairs(other.numOfChairs) {}

CPlane& CPlane::operator=(const CPlane& other) {
	if (this != &other) {
		this->model = other.model;
		this->numOfChairs = other.numOfChairs;
	}
	return *this;
}

int CPlane::getId() const
{
	return this->id;
}

string CPlane::getModel() const
{
	return this->model;
}

int CPlane::getNumOfChairs() const
{
	return this->numOfChairs;
}

void CPlane::takeOff(int flightMinutes) {
	 cout << "Plane is taking off for " << flightMinutes << " minutes" <<  endl;
}

void CPlane::SaveToFile(ofstream& file) const {
	file << id << " " << model << " " << numOfChairs << endl;
}

CPlane* CPlane::clone() const {
	return new CPlane(*this);
}

ostream& operator<<(ostream& os, const CPlane& plane) {
	os << "ID -->> " << plane.id <<
		"\n" << "Model -->> " << plane.model <<
		"\n" << "Num of chairs -->> " << plane.numOfChairs << "\n";
	return os;
}

bool CPlane::operator==(const CPlane& other) const {
	return (this->id == other.id && this->model == other.model && this->numOfChairs == other.numOfChairs);
}

void CPlane::SaveLastIdToFile(ofstream& file) {
	file << nextId << endl;
}

void CPlane::LoadLastIdFromFile(ifstream& file) {
	file >> nextId;
}


CPlane& CPlane::operator++() { // Prefix
	++numOfChairs;
	return *this;
}

CPlane CPlane::operator++(int) { // Postfix
	CPlane temp = *this;
	++numOfChairs;
	return temp;
}

CPlane::~CPlane()
{
}
