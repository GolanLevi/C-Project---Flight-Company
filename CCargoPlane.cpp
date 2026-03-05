#include "CCargoPlane.h"
#include "CCompStringException.h"
#include <iostream>

CCargoPlane::CCargoPlane(int numOfChairs, const string& model, float maxWeight, float maxVolume)
    : CPlane(numOfChairs, model), maxWeight(maxWeight), maxVolume(maxVolume), currentWeight(0), currentVolume(0) {
    if (maxWeight <= 0 || maxVolume <= 0) {
        throw CCompStringException("Improper weight or volume for a cargo plane.");
    }
}

CCargoPlane::CCargoPlane(const CCargoPlane& other)
    : CPlane(other), maxWeight(other.maxWeight), maxVolume(other.maxVolume), currentWeight(other.currentWeight), currentVolume(other.currentVolume) {}

CCargoPlane& CCargoPlane::operator=(const CCargoPlane& other) {
    if (this == &other) return *this;
    CPlane::operator=(other);
    maxWeight = other.maxWeight;
    maxVolume = other.maxVolume;
    currentWeight = other.currentWeight;
    currentVolume = other.currentVolume;
    return *this;
}

bool CCargoPlane::load(float weight, float volume) {
    if (currentWeight + weight > maxWeight || currentVolume + volume > maxVolume) {
        return false;
    }
    currentWeight += weight;
    currentVolume += volume;
    return true;
}

void CCargoPlane::takeOff(int flightMinutes) {
    cout << "Need to add " << flightMinutes << " to my log book" << endl;
}

CPlane* CCargoPlane::clone() const {
    return new CCargoPlane(*this);
}

ostream& operator<<(ostream& os, const CCargoPlane& plane) {
    os << static_cast<const CPlane&>(plane)
        << "Max Weight -->> " << plane.maxWeight << "\n"
        << "Max Volume -->> " << plane.maxVolume << "\n"
        << "Current Weight -->> " << plane.currentWeight << "\n"
        << "Current Volume -->> " << plane.currentVolume << "\n";
    return os;
}
