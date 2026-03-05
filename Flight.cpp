#include "Flight.h"
#include "CCompStringException.h"


Flight::Flight(const CFlightInfo& flightInfo, CPlane* plane)
    : flightInfo(flightInfo), plane(plane), crewCount(0) {
    for (int i = 0; i < MAX_CREW; i++) {
        crew[i] = nullptr;
    }
}

Flight::Flight(const string& dest, int flightNum, int minutes, int distance)
    : flightInfo(dest, flightNum, minutes, distance), plane(nullptr), crewCount(0) {
    for (int i = 0; i < MAX_CREW; i++) {
        crew[i] = nullptr;
    }
}

Flight::Flight(const Flight& other)
    : flightInfo(other.flightInfo), plane(other.plane ? new CPlane(*other.plane) : nullptr), crewCount(other.crewCount) {
    for (int i = 0; i < crewCount; i++) {
        crew[i] = other.crew[i]->clone();
    }
}

Flight& Flight::operator=(const Flight& other) {
    if (this == &other) {
        return *this;
    }

    delete plane;
    plane = nullptr;

    for (int i = 0; i < crewCount; i++) {
        delete crew[i];
        crew[i] = nullptr;
    }

    flightInfo = other.flightInfo;
    plane = other.plane ? new CPlane(*other.plane) : nullptr;
    crewCount = other.crewCount;
    for (int i = 0; i < crewCount; i++) {
        crew[i] = other.crew[i]->clone();  
    }

    return *this;
}

const CFlightInfo& Flight::getFlightInfo() const {
    return flightInfo;
}

CPlane* Flight::getPlane() const {
    return plane; 
}

void Flight::setPlane(CPlane* newPlane) {
    plane = newPlane;
}

bool Flight::TakeOff() {
    if (!plane) {
        throw CCompStringException("No plane assigned to this flight.");
    }

    cout << "Flight " << flightInfo.getFlightNum() << " is taking off." << endl;

    plane->takeOff(flightInfo.getMinutes());

    for (int i = 0; i < crewCount; i++) {
        if (crew[i] != nullptr) {
            crew[i]->takeOff(flightInfo.getMinutes());
        }
    }

    return true;
}

Flight& Flight::operator+(const CCrewMember& crewMember) {
    if (crewCount >= MAX_CREW) {
         cout << "No space for more crew members on this flight.\n";
        return *this;
    }

    for (int i = 0; i < crewCount; i++) {
        if (crew[i]->getEmployeeName() == crewMember.getEmployeeName()) {
             cout << "Crew member already assigned to this flight.\n";
            return *this;
        }
    }

    crew[crewCount] = crewMember.clone();  
    crewCount++;

    return *this;
}


bool Flight::operator==(const Flight& other) const {
    return flightInfo == other.flightInfo;
}

 ostream& operator<<( ostream& os, const Flight& flight) {
    os << "Flight Info: " <<
        "\n" << flight.flightInfo << "\n";
    if (flight.plane) {
        os << "Assigned Plane: \n" << *flight.plane << "\n";
    }
    else {
        os << "No plane assigned to this flight yet.\n";
    }

    os << "Crew Members (" << flight.crewCount << "/" << MAX_CREW << "):\n";
    for (int i = 0; i < flight.crewCount; i++) {
        os << *(flight.crew[i]) << "\n";
    }

    return os;
}

Flight::~Flight() {
    for (int i = 0; i < crewCount; ++i) {
        delete crew[i];
        crew[i] = nullptr;  
    }
    delete plane;
    plane = nullptr;  
}
