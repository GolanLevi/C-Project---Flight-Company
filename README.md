<div align="center">

# ✈️ Flight Company Management System

A C++ OOP project showcasing pointers, references, virtual functions, inheritance, polymorphism, operator overloading, exception handling, file I/O, and the Factory design pattern.

Course project for **Advanced C++ (10216)** at Afeka College of Engineering.

[![C++](https://img.shields.io/badge/C++-17-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org)
[![Visual Studio](https://img.shields.io/badge/Visual_Studio-2017+-5C2D91?logo=visualstudio&logoColor=white)](https://visualstudio.microsoft.com)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

[🇮🇱 לקריאה בעברית](README_HE.md)

</div>

---

## 📌 About

I built this project as part of an advanced C++ course. It was developed in 4 stages over a semester, and each stage added a new layer - from basic classes all the way to a full system with inheritance, exceptions, and file persistence.

The idea is to model a flight company - planes, crew, flights - and implement everything we learned in class on a real working system. What I like about this project is that it touches almost every major C++ topic in one place. It's not just theory exercises - it's a complete system where inheritance, exceptions, file I/O, and design patterns all work together.

### How it evolved:

1. **Parts 1-2** - Basic classes with operator overloading and manual memory management
2. **Part 3** - Inheritance and polymorphism (Pilot, Host, Cargo Plane)
3. **Part 4** - Custom exception hierarchy, file persistence, and Factory pattern

---

## 📋 Assignment Overview

The final part of the project (Part 4) required:

- **Exceptions** - Build an abstract `CFlightCompException` class with a `show()` method, and three derived classes: `CCompStringException` (logical errors), `CCompLimitException` (index out of bounds), and `CCompFileException` (file problems). Add exception throwing wherever validation is needed.
- **File I/O** - Add the ability to save and load the entire company data (crew, planes, flights) to a `.txt` file. Handle the plane ID counter persistence across save/load cycles.
- **Factory Pattern** - Implement `CPlaneCrewFactory` with static methods to create planes and crew members from user input or from a file.
- **operator[]** - Replace the old `GetPlane` with `operator[]` that allows both read and write access, with bounds checking.

The instructor provided a `main.cpp` for testing, a sample `Delta.txt` data file, and the `PlaneCrewFactory.h` header. These files are in the [`assignment_files/`](assignment_files/) directory for reference.

---

## 🧩 C++ Concepts Demonstrated

This is the reason this project is in my portfolio - it demonstrates hands-on experience with these topics:

### Object-Oriented Programming
| Concept | Where it's used |
|---------|-----------------|
| **Inheritance** | `CPilot` and `CHost` inherit from `CCrewMember`; `CCargoPlane` inherits from `CPlane` |
| **Polymorphism** | Virtual functions: `clone()`, `Print()`, `takeOff()`, `receiveHolidayGift()` |
| **Abstract classes** | `CCrewMember` with 6 pure virtual functions |
| **Encapsulation** | Private/protected members with public getters/setters |

### Operator Overloading
| Operator | Class | Purpose |
|----------|-------|---------|
| `<<` / `>>` | Multiple | Stream insertion/extraction for all classes |
| `==` / `!=` | Multiple | Comparison between objects |
| `+=` | `CCrewMember` | Add air time minutes (with validation and exceptions) |
| `++` (prefix/postfix) | `CPlane` | Increment seat count |
| `[]` | `CFlightCompany` | Access planes by index (throws on invalid index) |
| `+` | `Flight` | Add crew member to flight |
| `int()` | `CFlightInfo` | Implicit conversion to flight duration in minutes |

### Memory Management
| Technique | Details |
|-----------|---------|
| **Pointers (`new`/`delete`)** | All dynamic allocation handled explicitly, no smart pointers |
| **Deep copy** | Copy constructors and `operator=` create independent copies |
| **Clone pattern** | Virtual `clone()` for polymorphic copying |
| **Virtual destructors** | Base class destructors are virtual to prevent memory leaks |
| **References** | Const references for function parameters and return values |
| **`dynamic_cast`** | Runtime type identification for safe downcasting |

### Exception Handling
| Exception class | When it's thrown |
|----------------|-----------------|
| `CFlightCompException` | Abstract base class with pure virtual `show()` |
| `CCompStringException` | Invalid data, logical errors, bad constructor arguments |
| `CCompLimitException` | Array index out of bounds (operator[], GetCrewMember) |
| `CCompFileException` | File open/read/write failures |

### File I/O & Design Patterns
| Feature | Details |
|---------|---------|
| **File persistence** | Save/load company data to `.txt` files using `ifstream`/`ofstream` |
| **Factory pattern** | `CPlaneCrewFactory` - static methods to create objects from user input or file |
| **Static ID management** | `CPlane::nextId` saved to file and restored on load |

---

## 🏗️ Class Hierarchy

```mermaid
classDiagram
    CFlightCompException <|-- CCompStringException
    CFlightCompException <|-- CCompLimitException
    CFlightCompException <|-- CCompFileException

    CCrewMember <|-- CPilot
    CCrewMember <|-- CHost

    CPlane <|-- CCargoPlane

    CFlightCompany o-- CCrewMember
    CFlightCompany o-- CPlane
    CFlightCompany o-- Flight

    Flight o-- CFlightInfo
    Flight o-- CPlane
    Flight o-- CCrewMember

    CPilot o-- CAddress

    class CFlightCompException {
        <<abstract>>
        +show()* void
    }
    class CCompStringException {
        -message : string
        +show() void
    }
    class CCompLimitException {
        -limit : int
        +show() void
    }
    class CCompFileException {
        -filename : string
        +show() void
    }
    class CCrewMember {
        <<abstract>>
        #employeeName : string
        #airTime : int
        +clone()* CCrewMember*
        +Print()* void
        +takeOff(int)* void
        +operator+=(int) bool
        +SaveToFile(ofstream) void
    }
    class CPilot {
        -isCaptain : bool
        -employeeAdd : CAddress*
        +GoToSimulator() void
        +clone() CPilot*
    }
    class CHost {
        -hostType : HostType
        +clone() CHost*
    }
    class CPlane {
        #id : int
        #model : string
        #numOfChairs : int
        -nextId : static int
        +clone() CPlane*
        +operator++() CPlane&
        +SaveToFile(ofstream) void
    }
    class CCargoPlane {
        -maxWeight : float
        -maxVolume : float
        -currentWeight : float
        -currentVolume : float
        +load(float, float) bool
        +clone() CPlane*
    }
    class Flight {
        -flightInfo : CFlightInfo
        -plane : CPlane*
        -crew[] : CCrewMember*
        -crewCount : int
        +operator+(CCrewMember) Flight&
        +TakeOff() bool
    }
    class CFlightInfo {
        -flightNum : int
        -dest : string
        -minutes : int
        -distance : int
        +operator int() int
    }
    class CAddress {
        -cityName : string
        -streetName : string
        -houseNum : int
        +GetCurrentAddress() string
    }
    class CFlightCompany {
        -crews[] : CCrewMember*
        -planes[] : CPlane*
        -flights[] : Flight*
        +operator[](int) CPlane&
        +SaveToFile(string) void
        +takeOff(int) bool
        +Print(ostream) void
    }
    class CPlaneCrewFactory {
        +GetPlaneFromUser()$ CPlane*
        +GetCrewFromUser()$ CCrewMember*
        +GetPlaneFromFile(ifstream)$ CPlane*
        +GetCrewMemberFromFile(ifstream)$ CCrewMember*
    }
```

---

## 📁 Project Structure

```
FlightCompany/
├── main.cpp                    # Test program demonstrating all features
├── CFlightCompany.h / .cpp     # Company - manages crews, planes, flights
├── CCrewMember.h / .cpp        # Abstract crew member base class
├── CPilot.h / .cpp             # Pilot (inherits CCrewMember)
├── CHost.h / .cpp              # Host/Flight attendant (inherits CCrewMember)
├── CPlane.h / .cpp             # Base plane class
├── CCargoPlane.h / .cpp        # Cargo plane (inherits CPlane)
├── Flight.h / .cpp             # Flight with crew and plane assignment
├── CFlightInfo.h / .cpp        # Flight metadata (destination, duration, distance)
├── CAddress.h / .cpp           # Address value object
├── CPlaneCrewFactory.h / .cpp  # Factory - creates objects from user input or file
├── CFlightCompException.h      # Abstract exception base class
├── CCompStringException.h      # Exception for string/logic errors
├── CCompLimitException.h       # Exception for index out of bounds
├── CCompFileException.h        # Exception for file operations
│
└── assignment_files/           # Files provided by the instructor
    ├── main.cpp                # Reference main for testing
    ├── PlaneCrewFactory.h      # Header we needed to implement
    ├── Delta.txt               # Sample data file
    └── Delta_remarks.txt       # Same file with comments explaining the format
```

---

## 🚀 How to Build & Run

### With Visual Studio
1. Open `Golan&Dana_Project.sln` in Visual Studio 2017+
2. Build the solution (`Ctrl+Shift+B`)
3. Run (`F5`)

### With g++ (command line)
```bash
g++ -std=c++17 -o flight_company *.cpp
./flight_company
```

---

## 🎯 What the Program Does

The `main.cpp` test program demonstrates:

1. **Loading from file** - Reads company data from `Delta.txt` (catches `CCompFileException` if missing)
2. **Exception testing** - Creates objects with invalid data to trigger all exception types
3. **User input** - Uses `CPlaneCrewFactory` to get planes and crew from the user
4. **Flight management** - Creates flights, assigns planes and crew members
5. **File saving** - Saves all company data back to `Delta.txt` on exit

---

## 👥 Authors

- **Golan Levi**
- **Dana Kaplan**

---

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
