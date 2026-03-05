#pragma once
#include "CPlane.h"

using namespace std;

class CCargoPlane : public CPlane {
private:
    float maxWeight;
    float maxVolume;
    float currentWeight;
    float currentVolume;

public:
    CCargoPlane(int numOfChairs, const string& model, float maxWeight, float maxVolume);
    CCargoPlane(const CCargoPlane& other);
    CCargoPlane() = delete;

    CCargoPlane& operator=(const CCargoPlane& other);

    bool load(float weight, float volume);

    void takeOff(int flightMinutes) override;

    CPlane* clone() const override;

    friend ostream& operator<<(ostream& os, const CCargoPlane& plane);

    ~CCargoPlane() = default;
};