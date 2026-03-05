#pragma once
#include <string>
#include <iostream>
#include "CCrewMember.h"
#include "CAddress.h" 

using namespace std;

class CPilot : public CCrewMember {
private:
    bool      isCaptain;
    CAddress* employeeAdd;

public:
    CPilot() = delete;
    CPilot(const string& employeeName, bool isCaptain, CAddress* employeeAdd = nullptr);
    CPilot(const CPilot& other);
    CPilot& operator=(const CPilot& other);

    bool      getIsCaptain() const;
    CAddress* getEmployeeAdd() const;

    void setIsCaptain(bool isCaptain);
    void setEmployeeAdd(CAddress* employeeAdd);

    bool operator==(const CCrewMember& other) const override;
    bool operator!=(const CPilot& other) const;
    friend ostream& operator<<(ostream& os, const CPilot& pilot);

    void receiveHolidayGift() const override; 
    void receiveNewUniform() const override;    
    void takeOff(int flightMinutes) override;   
    void GoToSimulator() const;
    void Print() const override;

    CPilot* clone() const override;

    ~CPilot();
};
