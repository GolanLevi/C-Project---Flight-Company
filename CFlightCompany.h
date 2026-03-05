#pragma once
#include <string>
#include "CCrewMember.h"
#include "CPlane.h"
#include "Flight.h"
#include "CCargoPlane.h"
#include "CPilot.h"
#include "CHost.h"

using namespace std;

class CFlightCompany {
private:
    string name;

    static const int MAX_CREWS = 100;
    static const int MAX_PLANES = 50;
    static const int MAX_FLIGHTS = 200;

    CCrewMember* crews[MAX_CREWS];  
    CPlane*      planes[MAX_PLANES];  
    Flight*      flights[MAX_FLIGHTS];  

    int numOfCrews = 0;
    int numOfPlanes = 0;
    int numOfFlights = 0;

public:
    CFlightCompany() = delete;
    CFlightCompany(const string& name);

    CFlightCompany(const string& filename, int dummy);

    string  getName() const;
    CPlane* getPlane(int index) const;
    void    setName(const string& name);

    bool addPilot(const CPilot& pilot);
    bool addHost(const CHost& host);
    bool AddPlane(const CPlane& plane);
    bool AddFlight(const Flight& flight);
    bool addCrewToFlight(int flightNum, const string& employeeName);
    
    Flight*      findFlightByNumber(int flightNum) const;
    CCrewMember* findCrewMemberByName(const string& employeeName) const;
    CCrewMember* getCrewMember(int index) const;

    void pilotsToSimulator() const;
    void crewGetPresent() const;
    void crewGetUniform() const;
    bool takeOff(int flightNum);

    bool AddCrewMember(const CCrewMember& crew);

    CCrewMember* GetCrewMember(int index) const;
    Flight*      GetFlightByNum(int flightNum) const;

    int GetCargoCount() const;
    int GetCrewCount() const;

    void PilotsToSimulator() const;
    void CrewGetPresent() const;
    void CrewGetUniform() const;

    void Print(ostream& os) const;

    bool operator==(const CFlightCompany& other) const;

    CPlane& operator[](int index);
    void SaveToFile(const string& filename) const;

    friend ostream& operator<<(ostream& os, const CFlightCompany& company);

    virtual ~CFlightCompany();
};
