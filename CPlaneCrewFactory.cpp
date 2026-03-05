#include "CPlaneCrewFactory.h"
#include "CPlane.h"
#include "CCrewMember.h"
#include "CPilot.h"
#include "CHost.h"
#include "CFlightCompany.h"
#include <iostream>
#include <fstream>

using namespace std;

PlaneType CPlaneCrewFactory::GetPlaneType(const CPlane* pPlane) {
    const CCargoPlane* cargoPlane = dynamic_cast<const CCargoPlane*>(pPlane);
    if (cargoPlane != nullptr) {
        return eCargo;
    }
    return eRegular;
}

CrewType CPlaneCrewFactory::GetCrewType(const CCrewMember* pCrew) {
    if (dynamic_cast<const CPilot*>(pCrew) != nullptr) {
        return ePilot;
    }
    if (dynamic_cast<const CHost*>(pCrew) != nullptr) {
        return eHost;
    }
    return nofCrewType;
}

void CPlaneCrewFactory::GetCompanyDataFromUser(CFlightCompany& comp) {
    int numPlanes, numCrew;
    cout << "Enter the number of planes:";
    cin >> numPlanes;

    for (int i = 0; i < numPlanes; ++i) {
        CPlane* plane = GetPlaneFromUser();
        comp.AddPlane(*plane);
        delete plane;
    }

    cout << "Enter the number of staff members:";
    cin >> numCrew;

    for (int i = 0; i < numCrew; ++i) {
        CCrewMember* crew = GetCrewFromUser();
        comp.AddCrewMember(*crew);
        delete crew;
    }
}

CPlane* CPlaneCrewFactory::GetPlaneFromUser() {
    int numOfChairs;
    string model;

    cout << "Enter the number of seats on the plane:";
    cin >> numOfChairs;
    cout << "Enter the plane model:";
    cin >> model;

    return new CPlane(numOfChairs, model);  
}

CCrewMember* CPlaneCrewFactory::GetCrewFromUser() {
    string name;
    int crewType;

    cout << "Enter the name of the staff member:";
    cin >> name;
    cout << "Select crew member type (0 for Host, 1 for Pilot):";
    cin >> crewType;

    if (crewType == 0) {
        return new CHost(name, CHost::eRegular);  
    }
    else {
        return new CPilot(name, true, nullptr);  
    }
}

CCrewMember* CPlaneCrewFactory::GetCrewMemberFromFile(ifstream& inFile) {
    string name;
    int crewType;

    inFile >> name >> crewType;
    if (crewType == 0) {
        return new CHost(name, CHost::eRegular); 
    }
    else {
        return new CPilot(name, true, nullptr); 
    }
}

CPlane* CPlaneCrewFactory::GetPlaneFromFile(ifstream& inFile) {
    int numOfChairs;
    string model;
    inFile >> numOfChairs >> model;
    return new CPlane(numOfChairs, model); 
}
