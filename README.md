<div align="center">

# ✈️ Flight Company Management System

An object-oriented C++ system that simulates managing a flight company — including crew members, planes, flights, file persistence, and a custom exception hierarchy.

Built as a course project for **Advanced C++ (10216)** at the College of Management Academic Studies.

[![C++](https://img.shields.io/badge/C++-17-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org)
[![Visual Studio](https://img.shields.io/badge/Visual_Studio-2017+-5C2D91?logo=visualstudio&logoColor=white)](https://visualstudio.microsoft.com)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

[🇮🇱 לקריאה בעברית (Hebrew Version)](README_HE.md)

</div>

---

## 📌 About

I built this project as part of an advanced C++ course. It was developed in 4 stages over a semester, and each stage added a new layer of complexity. The idea is to model a flight company — planes, crew, flights — and implement everything we learned in class on a real working system.

What I like about this project is that it touches almost every major C++ topic in one place. It's not just theory exercises — it's a complete system where inheritance, exceptions, file I/O, and design patterns all work together.

### How the project evolved:

1. **Parts 1–2** — Basic classes with operator overloading and manual memory management
2. **Part 3** — Inheritance and polymorphism (Pilot, Host, Cargo Plane)
3. **Part 4** — Custom exception hierarchy, file persistence, and the Factory design pattern

---

## 🧩 C++ Concepts Demonstrated

This project covers the following C++ topics:

### Object-Oriented Programming
| Concept | Where it's used |
|---------|-----------------|
| **Inheritance** | `CPilot` and `CHost` inherit from `CCrewMember`; `CCargoPlane` inherits from `CPlane` |
| **Polymorphism** | Virtual functions (`clone()`, `Print()`, `takeOff()`, `receiveHolidayGift()`) |
| **Abstract classes** | `CCrewMember` has pure virtual functions (`clone`, `operator==`, `Print`, `receiveHolidayGift`, `receiveNewUniform`, `takeOff`) |
| **Encapsulation** | Private/protected members with public getters/setters |

### Operator Overloading
| Operator | Class | Purpose |
|----------|-------|---------|
| `<<` / `>>` | Multiple | Stream insertion/extraction for all classes |
| `==` / `!=` | Multiple | Comparison between objects |
| `+=` | `CCrewMember` | Add air time minutes (with validation) |
| `++` (prefix/postfix) | `CPlane` | Increment seat count |
| `[]` | `CFlightCompany` | Access planes by index (with bounds checking) |
| `+` | `Flight` | Add crew member to flight |
| `int()` | `CFlightInfo` | Implicit conversion to flight duration |

### Memory Management
| Technique | Details |
|-----------|---------|
| **Manual `new`/`delete`** | All dynamic allocation handled explicitly |
| **Deep copy** | Copy constructors and `operator=` create independent copies |
| **Clone pattern** | Virtual `clone()` for polymorphic copying |
| **Virtual destructors** | Prevent memory leaks when deleting through base pointers |
| **`dynamic_cast`** | Runtime type identification for downcasting |

### Exception Handling
| Exception class | Purpose |
|----------------|---------|
| `CFlightCompException` | Abstract base with pure virtual `show()` |
| `CCompStringException` | Invalid string data or logical errors |
| `CCompLimitException` | Array index out of bounds |
| `CCompFileException` | File open/read/write failures |

### File I/O & Design Patterns
| Feature | Details |
|---------|---------|
| **File persistence** | Save/load company data to `.txt` files |
| **Factory pattern** | `CPlaneCrewFactory` — creates planes/crew from user input or file |
| **Static ID management** | `CPlane::nextId` persisted across file save/load cycles |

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
    class CCrewMember {
        <<abstract>>
        #employeeName : string
        #airTime : int
        +clone()* CCrewMember*
        +Print()* void
        +takeOff(int)* void
        +operator+=(int) bool
    }
    class CPilot {
        -isCaptain : bool
        -employeeAdd : CAddress*
        +GoToSimulator() void
    }
    class CHost {
        -hostType : HostType
        +enum HostType
    }
    class CPlane {
        #id : int
        #model : string
        #numOfChairs : int
        -nextId : static int
        +clone() CPlane*
        +operator++() CPlane&
        +SaveToFile() void
    }
    class CCargoPlane {
        -maxWeight : float
        -maxVolume : float
        +load(float, float) bool
    }
    class CFlightCompany {
        -crews[] : CCrewMember*
        -planes[] : CPlane*
        -flights[] : Flight*
        +operator[](int) CPlane&
        +SaveToFile() void
        +takeOff(int) bool
    }
    class CPlaneCrewFactory {
        +GetPlaneFromUser()$ CPlane*
        +GetCrewFromUser()$ CCrewMember*
        +GetPlaneFromFile()$ CPlane*
    }
```

---

## 📁 Project Structure

```
FlightCompany/
├── main.cpp                    # Test program demonstrating all features
├── CFlightCompany.h / .cpp     # Company — manages crews, planes, flights
├── CCrewMember.h / .cpp        # Abstract crew member base class
├── CPilot.h / .cpp             # Pilot (inherits CCrewMember)
├── CHost.h / .cpp              # Host/Flight attendant (inherits CCrewMember)
├── CPlane.h / .cpp             # Base plane class
├── CCargoPlane.h / .cpp        # Cargo plane (inherits CPlane)
├── Flight.h / .cpp             # Flight with crew and plane assignment
├── CFlightInfo.h / .cpp        # Flight metadata (destination, duration, distance)
├── CAddress.h / .cpp           # Address value object
├── CPlaneCrewFactory.h / .cpp  # Factory — creates objects from user input or file
├── CFlightCompException.h      # Abstract exception base class
├── CCompStringException.h      # Exception for string/logic errors
├── CCompLimitException.h       # Exception for index out of bounds
├── CCompFileException.h        # Exception for file operations
└── Delta.txt                   # Sample data file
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

1. **Loading from file** — Reads company data from `Delta.txt` (catches `CCompFileException` if missing)
2. **Exception testing** — Tries creating objects with invalid data to trigger all exception types
3. **User input** — Uses `CPlaneCrewFactory` to get planes and crew from the user
4. **Flight management** — Creates flights, assigns planes and crew members
5. **File saving** — Saves all company data back to `Delta.txt` on exit

---

## 👥 Authors

- **Golan Levi**
- **Dana Kaplan**

---

## 📄 License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.
