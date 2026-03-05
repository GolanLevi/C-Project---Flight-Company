<div align="center">

# ✈️ מערכת ניהול חברת תעופה

פרויקט C++ מונחה עצמים המדגים עבודה עם מצביעים, הפניות, פונקציות וירטואליות, ירושה, פולימורפיזם, העמסת אופרטורים, חריגות, קריאה/כתיבה לקבצים ותבנית Factory.

פרויקט קורס **C++ מתקדם (10216)** - מכללת אפקה להנדסה

[![C++](https://img.shields.io/badge/C++-17-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org)
[![Visual Studio](https://img.shields.io/badge/Visual_Studio-2017+-5C2D91?logo=visualstudio&logoColor=white)](https://visualstudio.microsoft.com)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

[🇬🇧 Read in English](README.md)

</div>

---

<div dir="rtl">

## 📌 על הפרויקט

הפרויקט הזה נבנה כחלק מקורס C++ מתקדם ופותח ב-4 שלבים לאורך הסמסטר. בכל שלב הוספנו שכבה נוספת של מורכבות - מהמחלקות הבסיסיות ועד למערכת מלאה עם ירושה, חריגות וקבצים.

הרעיון הוא לדמות חברת תעופה: יש מטוסים, אנשי צוות (טייסים ודיילים), טיסות, ומערכת שמנהלת את הכל. מה שאני אוהב בפרויקט הזה זה שהוא נוגע כמעט בכל נושא מרכזי ב-C++ במקום אחד. זה לא תרגילים תיאורטיים - זו מערכת שלמה שבה ירושה, חריגות, קבצים ותבניות עיצוב עובדים יחד.

### איך הפרויקט התפתח:

1. **חלק 1-2** - מחלקות בסיסיות, העמסת אופרטורים, ניהול זיכרון ידני
2. **חלק 3** - ירושה ופולימורפיזם (טייס, דייל/ת, מטוס מטען)
3. **חלק 4** - מערכת חריגות, קריאה/כתיבה מקבצים, ותבנית Factory

</div>

---

<div dir="rtl">

## 📋 דרישות המטלה (חלק 4 - סופי)

החלק הסופי של הפרויקט דרש:

- **חריגות** - בניית מחלקה אבסטרקטית `CFlightCompException` עם פונקציה `show()`, ושלוש מחלקות יורשות: `CCompStringException` (שגיאות לוגיות), `CCompLimitException` (אינדקס מחוץ לטווח), `CCompFileException` (בעיות קבצים). הוספת זריקת חריגות בכל מקום שדרוש ולידציה.
- **קריאה/כתיבה לקבצים** - שמירה וטעינה של כל נתוני החברה (צוות, מטוסים, טיסות) מקובץ `.txt`. כולל שמירת ה-ID האחרון של המטוסים בין שמירות.
- **Factory Pattern** - מימוש `CPlaneCrewFactory` עם פונקציות סטטיות ליצירת מטוסים ואנשי צוות מקלט המשתמש או מקובץ.
- **operator[]** - החלפת `GetPlane` הישנה באופרטור `[]` שמאפשר גם קריאה וגם כתיבה, עם בדיקת גבולות.

המרצה סיפק `main.cpp` לבדיקה, קובץ `Delta.txt` לדוגמה, ו-`PlaneCrewFactory.h` שהיה צריך לממש. הקבצים האלה נמצאים בתיקיית [`assignment_files/`](assignment_files/) לעיון.

</div>

---

<div dir="rtl">

## 🧩 מה הפרויקט מדגים מבחינת C++

הרשימה הזו מסכמת את כל מה שלמדתי בקורס ויישמתי בפרויקט. בעצם, בשביל זה הפרויקט נמצא בתיק העבודות - הוא מראה שאני יודע לעבוד עם הכלים האלה בפועל.

### תכנות מונחה עצמים

</div>

| קונספט | איפה זה מיושם |
|--------|---------------|
| **ירושה** | `CPilot` ו-`CHost` יורשים מ-`CCrewMember`; `CCargoPlane` יורש מ-`CPlane` |
| **פולימורפיזם** | פונקציות וירטואליות: `clone()`, `Print()`, `takeOff()`, `receiveHolidayGift()` |
| **מחלקות אבסטרקטיות** | `CCrewMember` עם 6 פונקציות pure virtual |
| **אנקפסולציה** | שדות `private`/`protected` עם getters/setters |

<div dir="rtl">

### העמסת אופרטורים

</div>

| אופרטור | מחלקה | מה הוא עושה |
|---------|-------|------------|
| `<<` / `>>` | מרובות | הדפסה וקליטה מ-stream |
| `==` / `!=` | מרובות | השוואה בין אובייקטים |
| `+=` | `CCrewMember` | הוספת דקות אוויר (עם ולידציה וחריגות) |
| `++` (prefix/postfix) | `CPlane` | הוספת מושב למטוס |
| `[]` | `CFlightCompany` | גישה למטוס לפי אינדקס (זורק חריגה על אינדקס לא חוקי) |
| `+` | `Flight` | הוספת איש צוות לטיסה |
| `int()` | `CFlightInfo` | המרה מרומזת למשך הטיסה בדקות |

<div dir="rtl">

### ניהול זיכרון

</div>

| טכניקה | פירוט |
|--------|-------|
| **מצביעים (`new`/`delete`)** | כל ההקצאות הדינמיות מנוהלות ידנית, ללא smart pointers |
| **העתקה עמוקה** | Copy constructors ו-`operator=` שיוצרים עותקים עצמאיים |
| **Clone Pattern** | פונקציה וירטואלית `clone()` להעתקה פולימורפית |
| **Virtual Destructors** | ה-destructors במחלקות הבסיס הם virtual למניעת דליפות זיכרון |
| **הפניות (References)** | const references לפרמטרים וערכי החזרה |
| **`dynamic_cast`** | זיהוי טיפוס בזמן ריצה (RTTI) ל-downcasting בטוח |

<div dir="rtl">

### חריגות

</div>

| מחלקת חריגה | מתי נזרקת |
|-------------|----------|
| `CFlightCompException` | מחלקה אבסטרקטית בסיסית עם `show()` |
| `CCompStringException` | נתון לא חוקי, שגיאה לוגית, ארגומנטים שגויים בבנאי |
| `CCompLimitException` | אינדקס מערך מחוץ לטווח (`operator[]`, `GetCrewMember`) |
| `CCompFileException` | כשל בפתיחה/קריאה/כתיבה של קובץ |

<div dir="rtl">

### קבצים ותבניות עיצוב

</div>

| יכולת | פירוט |
|-------|-------|
| **שמירה/טעינה מקובץ** | כל נתוני החברה נשמרים ונטענים מקובץ `.txt` דרך `ifstream`/`ofstream` |
| **Factory Pattern** | `CPlaneCrewFactory` - פונקציות סטטיות ליצירת אובייקטים מקלט או מקובץ |
| **ניהול ID סטטי** | `CPlane::nextId` נשמר בקובץ ונטען בחזרה |

---

<div dir="rtl">

## 🏗️ היררכיית המחלקות

</div>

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

<div dir="rtl">

## 📁 מבנה הפרויקט

</div>

```
FlightCompany/
├── main.cpp                    # תוכנית בדיקה שמדגימה את כל היכולות
├── CFlightCompany.h / .cpp     # חברת תעופה - מנהלת צוותים, מטוסים וטיסות
├── CCrewMember.h / .cpp        # מחלקה אבסטרקטית - איש צוות אוויר
├── CPilot.h / .cpp             # טייס (יורש מ-CCrewMember)
├── CHost.h / .cpp              # דייל/ת (יורש מ-CCrewMember)
├── CPlane.h / .cpp             # מטוס - מחלקת בסיס
├── CCargoPlane.h / .cpp        # מטוס מטען (יורש מ-CPlane)
├── Flight.h / .cpp             # טיסה - כוללת צוות ומטוס
├── CFlightInfo.h / .cpp        # מידע על טיסה (יעד, משך, מרחק)
├── CAddress.h / .cpp           # כתובת
├── CPlaneCrewFactory.h / .cpp  # Factory - יצירת אובייקטים מקלט/קובץ
├── CFlightCompException.h      # מחלקת חריגה אבסטרקטית
├── CCompStringException.h      # חריגה - שגיאות מחרוזת/לוגיקה
├── CCompLimitException.h       # חריגה - אינדקס מחוץ לטווח
├── CCompFileException.h        # חריגה - בעיות קבצים
│
└── assignment_files/           # קבצים שסופקו ע"י המרצה
    ├── main.cpp                # main לבדיקה
    ├── PlaneCrewFactory.h      # header שהיה צריך לממש
    ├── Delta.txt               # קובץ נתונים לדוגמה
    └── Delta_remarks.txt       # אותו קובץ עם הערות שמסבירות את הפורמט
```

---

<div dir="rtl">

## 🚀 הרצה

### עם Visual Studio
1. פתחו את `Golan&Dana_Project.sln` ב-Visual Studio 2017 ומעלה
2. בנו את הפרויקט (`Ctrl+Shift+B`)
3. הריצו (`F5`)

### עם g++ (שורת פקודה)

</div>

```bash
g++ -std=c++17 -o flight_company *.cpp
./flight_company
```

---

<div dir="rtl">

## 🎯 מה התוכנית עושה

ה-`main.cpp` מדגים:

1. **טעינה מקובץ** - קורא נתוני חברת תעופה מ-`Delta.txt` (תופס `CCompFileException` אם הקובץ חסר)
2. **בדיקת חריגות** - מנסה ליצור אובייקטים עם נתונים לא חוקיים כדי להפעיל את כל סוגי החריגות
3. **קלט מהמשתמש** - משתמש ב-`CPlaneCrewFactory` לקלוט מטוסים וצוות
4. **ניהול טיסות** - יוצר טיסות, מקצה מטוסים ואנשי צוות
5. **שמירה לקובץ** - שומר את כל הנתונים חזרה ל-`Delta.txt` ביציאה

</div>

---

<div dir="rtl">

## 👥 כותבים

- **גולן לוי**
- **דנה קפלן**

## 📄 רישיון

הפרויקט תחת רישיון MIT - ראו את קובץ [LICENSE](LICENSE) לפרטים.

</div>
