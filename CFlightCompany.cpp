#include "CFlightCompany.h"
#include "CCrewMember.h"
#include "CCompLimitException.h"
#include "CCompFileException.h"
#include <iostream>
#include <typeinfo>
#include <fstream>
#include "CPlaneCrewFactory.h"
#include "CCompStringException.h"

CFlightCompany::CFlightCompany(const string& name) : name(name), numOfCrews(0), numOfPlanes(0), numOfFlights(0) {
    for (int i = 0; i < MAX_CREWS; ++i) crews[i] = nullptr;
    for (int i = 0; i < MAX_PLANES; ++i) planes[i] = nullptr;
    for (int i = 0; i < MAX_FLIGHTS; ++i) flights[i] = nullptr;
}

CFlightCompany::CFlightCompany(const string& filename, int dummy) {
    ifstream file(filename);
    if (!file) {
        throw CCompFileException(filename);
    }

    file >> name;
    int numCrewMembers, numPlanes, numFlights;

    file >> numCrewMembers;
    for (int i = 0; i < numCrewMembers; ++i) {
        crews[numOfCrews++] = CPlaneCrewFactory::GetCrewMemberFromFile(file);
    }

    file >> numPlanes;
    for (int i = 0; i < numPlanes; ++i) {
        planes[numOfPlanes++] = CPlaneCrewFactory::GetPlaneFromFile(file);
    }

    file >> numFlights;
    for (int i = 0; i < numFlights; ++i) {
        string destination;
        int flightNum, minutes, distance, planeIndex;
        file >> destination >> flightNum >> minutes >> distance >> planeIndex;
        flights[numOfFlights++] = new Flight(destination, flightNum, minutes, distance);
    }

    CPlane::LoadLastIdFromFile(file);
}


string CFlightCompany::getName() const {
    return this->name;
}

CPlane* CFlightCompany::getPlane(int index) const {
    if (index >= 0 && index < numOfPlanes) {
        return planes[index];
    }
    return nullptr;
}

void CFlightCompany::setName(const string& name) {
    this->name = name;
}

bool CFlightCompany::addPilot(const CPilot& pilot) {
    for (int i = 0; i < numOfCrews; ++i) {
        if (crews[i]->getEmployeeName() == pilot.getEmployeeName()) {
            return false;
        }
    }

    if (numOfCrews < MAX_CREWS) {
        crews[numOfCrews++] = new CPilot(pilot);
        return true;
    }
    return false;
}

bool CFlightCompany::addHost(const CHost& host) {
    for (int i = 0; i < numOfCrews; ++i) {
        if (crews[i]->getEmployeeName() == host.getEmployeeName()) {
            return false;
        }
    }

    if (numOfCrews < MAX_CREWS) {
        crews[numOfCrews++] = new CHost(host);
        return true;
    }
    return false;
}

bool CFlightCompany::AddPlane(const CPlane& plane) {
    if (numOfPlanes >= MAX_PLANES) {
        cout << "Cannot add more planes, max capacity reached." << endl;
        return false;
    }

    for (int i = 0; i < numOfPlanes; ++i) {
        if (planes[i] != nullptr && planes[i]->getId() == plane.getId()) {
            cout << "Plane with ID " << plane.getId() << " already exists!" << endl;
            return false;
        }
    }

    CPlane* newPlane = plane.clone();
    if (newPlane == nullptr) {
        cout << "Failed to clone the plane." << endl;
        return false;
    }

    planes[numOfPlanes++] = newPlane;

    CCargoPlane* cargoPlane = dynamic_cast<CCargoPlane*>(newPlane);
    if (cargoPlane != nullptr) {
        cout << "Cargo Plane added with ID " << newPlane->getId() << endl;
    }
    else {
        cout << "Regular Plane added with ID " << newPlane->getId() << endl;
    }

    return true;
}

bool CFlightCompany::AddFlight(const Flight& flight) {
    for (int i = 0; i < numOfFlights; ++i) {
        if (flights[i]->getFlightInfo().getFlightNum() == flight.getFlightInfo().getFlightNum()) return false;
    }

    if (numOfFlights < MAX_FLIGHTS) {
        flights[numOfFlights++] = new Flight(flight);
        return true;
    }
    return false;
}

bool CFlightCompany::addCrewToFlight(int flightNum, const string& employeeName) {
    Flight* flight = findFlightByNumber(flightNum);
    CCrewMember* crew = findCrewMemberByName(employeeName);

    if (flight && crew) {
        *flight + *crew;
        return true;
    }
    return false;
}

Flight* CFlightCompany::findFlightByNumber(int flightNum) const {
    for (int i = 0; i < numOfFlights; ++i) {
        if (flights[i]->getFlightInfo().getFlightNum() == flightNum) {
            return flights[i];
        }
    }
    return nullptr;
}

CCrewMember* CFlightCompany::findCrewMemberByName(const string& employeeName) const {
    for (int i = 0; i < numOfCrews; ++i) {
        if (crews[i]->getEmployeeName() == employeeName) {
            return crews[i];
        }
    }
    return nullptr;
}

CCrewMember* CFlightCompany::getCrewMember(int index) const {
    if (index >= 0 && index < numOfCrews) {
        return crews[index];
    }
    return nullptr;
}

void CFlightCompany::pilotsToSimulator() const {
    for (int i = 0; i < numOfCrews; ++i) {
        CPilot* pilot = dynamic_cast<CPilot*>(crews[i]);
        if (pilot) {
            pilot->GoToSimulator();
        }
    }
}

void CFlightCompany::crewGetPresent() const {
    for (int i = 0; i < numOfCrews; ++i) {
        crews[i]->receiveHolidayGift();
    }
}

void CFlightCompany::crewGetUniform() const {
    for (int i = 0; i < numOfCrews; ++i) {
        crews[i]->receiveNewUniform();
    }
}

bool CFlightCompany::takeOff(int flightNum) {
    Flight* flight = findFlightByNumber(flightNum);
    if (!flight) return false;
    CPlane* plane = flight->getPlane();
    if (!plane) return false;

    int pilotCount = 0;
    int superHostCount = 0;

    for (int i = 0; i < numOfCrews; ++i) {
        CPilot* pilot = dynamic_cast<CPilot*>(crews[i]);
        if (pilot) {
            pilotCount++;
        }

        CHost* host = dynamic_cast<CHost*>(crews[i]);
        if (host && host->getHostType() == CHost::eSuper) {
            superHostCount++;
        }
    }

    if (dynamic_cast<CCargoPlane*>(plane)) {
        if (pilotCount >= 1) {
            plane->takeOff(flight->getFlightInfo().getFlightTime());
            return true;
        }
    }
    else {
        if (pilotCount == 1 && superHostCount <= 1) {
            plane->takeOff(flight->getFlightInfo().getFlightTime());
            return true;
        }
    }
    return false;
}

bool CFlightCompany::AddCrewMember(const CCrewMember& crew)
{
    for (int i = 0; i < numOfCrews; i++) {
        if (crews[i] != nullptr && crews[i]->getEmployeeName() == crew.getEmployeeName()) {
            cout << "Crew member already exists." << endl;
            return false;
        }
    }
    if (numOfCrews < MAX_CREWS) {
        crews[numOfCrews] = crew.clone();
        numOfCrews++;
        return true;
    }
    return false;
}

CCrewMember* CFlightCompany::GetCrewMember(int index) const{
    if (index < 0 || index >= numOfCrews) {
        throw CCompLimitException(numOfCrews);
    }
    return crews[index];
}

Flight* CFlightCompany::GetFlightByNum(int flightNum) const {
    for (int i = 0; i < numOfFlights; ++i) {
        if (flights[i]->getFlightInfo().getFlightNum() == flightNum) {
            return flights[i];
        }
    }
    return nullptr;
}

int CFlightCompany::GetCargoCount() const {
    int count = 0;
    for (int i = 0; i < numOfPlanes; ++i) {
        if (planes[i] == nullptr) {
            cout << "Error: Null pointer at index " << i << endl;
            continue;
        }

        CCargoPlane* cargoPlane = dynamic_cast<CCargoPlane*>(planes[i]);
        if (cargoPlane) {
            count++;
        }
    }
    return count;
}

int CFlightCompany::GetCrewCount() const {
    return numOfCrews;
}


void CFlightCompany::PilotsToSimulator() const {
    for (int i = 0; i < numOfCrews; ++i) {
        if (crews[i] != nullptr) {
            CPilot* pilot = dynamic_cast<CPilot*>(crews[i]);
            if (pilot) {
                pilot->GoToSimulator();
            }
        }
    }
}

void CFlightCompany::CrewGetPresent() const {
    for (int i = 0; i < numOfCrews; ++i) {
        crews[i]->receiveHolidayGift();
    }
}

void CFlightCompany::CrewGetUniform() const {
    for (int i = 0; i < numOfCrews; ++i) {
        crews[i]->receiveNewUniform();
    }
}

void CFlightCompany::Print(ostream& os) const {
    if (name.empty()) {
        throw CCompStringException("There is no name for the airline.");
    }
    os << *this;
}

bool CFlightCompany::operator==(const CFlightCompany& other) const {
    return (name == other.name &&
        numOfCrews == other.numOfCrews &&
        numOfPlanes == other.numOfPlanes &&
        numOfFlights == other.numOfFlights);
}


void CFlightCompany::SaveToFile(const string& filename) const {
    ofstream file(filename);
    if (!file) {
        throw CCompFileException(filename);
    }

    file << name << endl;
    file << numOfCrews << endl;
    for (int i = 0; i < numOfCrews; ++i) {
        crews[i]->SaveToFile(file);
    }

    file << numOfPlanes << endl;
    for (int i = 0; i < numOfPlanes; ++i) {
        planes[i]->SaveToFile(file);
    }

    file << numOfFlights << endl;
    for (int i = 0; i < numOfFlights; ++i) {
        file << flights[i]->getFlightInfo().getDest() << " " << flights[i]->getFlightInfo().getFlightNum() << " "
            << flights[i]->getFlightInfo().getMinutes() << " " << flights[i]->getFlightInfo().getDistance() << endl;
    }

    CPlane::SaveLastIdToFile(file);
}


CPlane& CFlightCompany::operator[](int index) {
    if (index < 0 || index >= numOfPlanes) {
        throw CCompLimitException(numOfPlanes);
    }
    return *planes[index];
}

CFlightCompany::~CFlightCompany() {
    for (int i = 0; i < numOfPlanes; ++i) {
        delete planes[i];
    }
    for (int i = 0; i < numOfCrews; ++i) {
        delete crews[i];
    }
    for (int i = 0; i < numOfFlights; ++i) {
        delete flights[i];
    }
}

ostream& operator<<(ostream& os, const CFlightCompany& company) {
    os << "Flight Company -->> " << company.name
        << "\nNumber of Crew members -->> " << company.numOfCrews << endl;

    for (int i = 0; i < company.numOfCrews; ++i) {
        company.crews[i]->Print();
    }

    os << "\nNumber of planes -->> " << company.numOfPlanes
        << "\nNumber of flights -->> " << company.numOfFlights << "\n";

    return os;
}

