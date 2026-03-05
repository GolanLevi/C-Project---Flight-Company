#include "CPilot.h"

CPilot::CPilot(const  string& employeeName, bool isCaptain, CAddress* employeeAdd)
    : CCrewMember(employeeName, 0), isCaptain(isCaptain), employeeAdd(employeeAdd ? new CAddress(*employeeAdd) : nullptr) {}

CPilot::CPilot(const CPilot& other)
    : CCrewMember(other), isCaptain(other.isCaptain), employeeAdd(nullptr) {
    if (other.employeeAdd != nullptr) {
        employeeAdd = new CAddress(*other.employeeAdd);
    }
}

CPilot& CPilot::operator=(const CPilot& other) {
    if (this == &other) return *this;
    CCrewMember::operator=(other);
    isCaptain = other.isCaptain;

    if (employeeAdd != nullptr) {
        delete employeeAdd;
        employeeAdd = nullptr;
    }

    if (other.employeeAdd != nullptr) {
        employeeAdd = new CAddress(*other.employeeAdd);
    }
    else {
        employeeAdd = nullptr;  
    }

    return *this;
}

CPilot* CPilot::clone() const {
    return new CPilot(*this);  
}

bool CPilot::getIsCaptain() const {
    return this->isCaptain;
}

CAddress* CPilot::getEmployeeAdd() const {
    return this->employeeAdd;
}

void CPilot::setIsCaptain(bool isCaptain) {
    this->isCaptain = isCaptain;
}

void CPilot::setEmployeeAdd(CAddress* employeeAdd) {
    if (this->employeeAdd != nullptr) {
        delete this->employeeAdd;  
    }
    this->employeeAdd = employeeAdd ? new CAddress(*employeeAdd) : nullptr;
}

bool CPilot::operator==(const CCrewMember& other) const {
    const CPilot* otherPilot = dynamic_cast<const CPilot*>(&other);
    if (!otherPilot) return false;

    return employeeName == otherPilot->employeeName &&
        ((employeeAdd == nullptr && otherPilot->employeeAdd == nullptr) ||
            (employeeAdd != nullptr && otherPilot->employeeAdd != nullptr && *employeeAdd == *otherPilot->employeeAdd));
}

bool CPilot::operator!=(const CPilot& other) const {
    return !(*this == other);
}

ostream& operator<<(ostream& os, const CPilot& pilot) {
    os << "Pilot -->> " << pilot.employeeName
        << "\n" << "Air Minutes -->> " << pilot.airTime
        << "\n" << (pilot.isCaptain ? "Captain" : "Not a Captain");

    if (pilot.employeeAdd != nullptr) {
        os << "\n" << "Address -->> " << *pilot.employeeAdd;
    }
    else {
        os << "\n" << "Address -->> Not updated";
    }

    return os;
}

void CPilot::receiveHolidayGift() const {
    cout << employeeName << " thanking the company for receiving the holiday gift." << endl;
}

void CPilot::receiveNewUniform() const {
    cout << employeeName << ": this is the fifth time I get a new uniform – this is a waste of money!" << endl;
}

void CPilot::GoToSimulator() const {
    cout << "Pilot " << employeeName << " got the message and will come soon." << endl;
}

void CPilot::Print() const {
    cout << "Pilot -->> " << employeeName
        << "\nAir Minutes -->> " << airTime
        << "\n" << (isCaptain ? "Captain" : "Not a Captain");

    if (employeeAdd != nullptr) {
        cout << "\nAddress -->> " << employeeAdd->GetCurrentAddress();
    }
    else {
        cout << "\nAddress -->> Not updated";
    }
    cout << endl;
}


void CPilot::takeOff(int flightMinutes) {
    int bonusMinutes = isCaptain ? static_cast<int>(flightMinutes * 0.10) : 0;
    airTime += flightMinutes + bonusMinutes;
}

CPilot::~CPilot() {
    delete employeeAdd;  
    employeeAdd = nullptr;
}
