<div align="center">

# ✈️ מערכת ניהול חברת תעופה

מערכת מונחית עצמים ב-C++ שמדלה חברת תעופה — כולל צוות אוויר, מטוסים, טיסות, שמירה לקבצים ומערכת חריגות מותאמת.

פרויקט קורס **C++ מתקדם (10216)** — המכללה למינהל

[![C++](https://img.shields.io/badge/C++-17-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org)
[![Visual Studio](https://img.shields.io/badge/Visual_Studio-2017+-5C2D91?logo=visualstudio&logoColor=white)](https://visualstudio.microsoft.com)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

[🇬🇧 Read in English](README.md)

</div>

---

<div dir="rtl">

## 📌 על הפרויקט

הפרויקט הזה נבנה כחלק מקורס C++ מתקדם, ופותח ב-4 שלבים לאורך הסמסטר. בכל שלב הוספנו שכבה נוספת של מורכבות — מהמחלקות הבסיסיות ועד למערכת מלאה עם ירושה, חריגות וקבצים.

הרעיון הוא לדמות חברת תעופה: יש מטוסים, אנשי צוות (טייסים ודיילי/ות), טיסות, ומערכת שמנהלת את הכל. בנינו את זה ככה שכל חלק מהקורס מיושם בפועל — לא רק בתיאוריה.

### איך הפרויקט התפתח:

1. **חלק 1–2** — מחלקות בסיסיות, operator overloading, ניהול זיכרון ידני
2. **חלק 3** — ירושה ופולימורפיזם (טייס, דייל/ת, מטוס מטען)
3. **חלק 4** — חריגות מותאמות, קריאה/כתיבה מקבצים, ו-Factory Pattern

</div>

---

<div dir="rtl">

## 🧩 מה הפרויקט מדגים מבחינת C++

הרשימה הזו מסכמת את כל הנושאים שלמדנו בקורס ויישמנו בפרויקט. זה בעצם הסיבה שהפרויקט הזה נמצא בתיק העבודות — הוא מראה שאני יודע לעבוד עם הכלים האלה בפועל.

### תכנות מונחה עצמים

</div>

| קונספט | איפה זה מיושם |
|--------|---------------|
| **ירושה** | `CPilot` ו-`CHost` יורשים מ-`CCrewMember`; `CCargoPlane` יורש מ-`CPlane` |
| **פולימורפיזם** | פונקציות וירטואליות: `clone()`, `Print()`, `takeOff()`, `receiveHolidayGift()` |
| **מחלקות אבסטרקטיות** | `CCrewMember` עם pure virtual functions |
| **אנקפסולציה** | שדות `private`/`protected` עם getters/setters |

<div dir="rtl">

### העמסת אופרטורים (Operator Overloading)

</div>

| אופרטור | מחלקה | מה הוא עושה |
|---------|-------|------------|
| `<<` / `>>` | מרובות | הדפסה וקליטה מ-stream |
| `==` / `!=` | מרובות | השוואה בין אובייקטים |
| `+=` | `CCrewMember` | הוספת דקות אוויר (עם ולידציה) |
| `++` (prefix/postfix) | `CPlane` | הוספת מושב למטוס |
| `[]` | `CFlightCompany` | גישה למטוס לפי אינדקס (עם בדיקת גבולות) |
| `+` | `Flight` | הוספת איש צוות לטיסה |
| `int()` | `CFlightInfo` | המרה מרומזת למשך הטיסה בדקות |

<div dir="rtl">

### ניהול זיכרון

</div>

| טכניקה | פירוט |
|--------|-------|
| **`new`/`delete` ידני** | כל ההקצאות הדינמיות מנוהלות ידנית |
| **העתקה עמוקה (Deep Copy)** | Copy constructors ו-`operator=` שיוצרים עותקים עצמאיים |
| **Clone Pattern** | פונקציה וירטואלית `clone()` להעתקה פולימורפית |
| **Virtual Destructors** | מונע דליפות זיכרון במחיקה דרך מצביע בסיס |
| **`dynamic_cast`** | זיהוי טיפוס בזמן ריצה (RTTI) |

<div dir="rtl">

### חריגות (Exceptions)

</div>

| מחלקת חריגה | מתי נזרקת |
|-------------|----------|
| `CFlightCompException` | מחלקה אבסטרקטית בסיסית עם `show()` |
| `CCompStringException` | נתון לא חוקי או שגיאה לוגית |
| `CCompLimitException` | אינדקס מערך מחוץ לטווח |
| `CCompFileException` | כשל בפתיחה/קריאה/כתיבה של קובץ |

<div dir="rtl">

### קבצים ותבניות עיצוב

</div>

| יכולת | פירוט |
|-------|-------|
| **שמירה/טעינה מקובץ** | כל נתוני החברה נשמרים ונטענים מקובץ `.txt` |
| **Factory Pattern** | `CPlaneCrewFactory` — יוצר מטוסים וצוות מקלט המשתמש או מקובץ |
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

<div dir="rtl">

## 📁 מבנה הפרויקט

</div>

```
FlightCompany/
├── main.cpp                    # תוכנית בדיקה שמדגימה את כל היכולות
├── CFlightCompany.h / .cpp     # חברת תעופה — מנהלת צוותים, מטוסים וטיסות
├── CCrewMember.h / .cpp        # מחלקה אבסטרקטית — איש צוות אוויר
├── CPilot.h / .cpp             # טייס (יורש מ-CCrewMember)
├── CHost.h / .cpp              # דייל/ת (יורש מ-CCrewMember)
├── CPlane.h / .cpp             # מטוס — מחלקת בסיס
├── CCargoPlane.h / .cpp        # מטוס מטען (יורש מ-CPlane)
├── Flight.h / .cpp             # טיסה — כוללת צוות ומטוס
├── CFlightInfo.h / .cpp        # מידע על טיסה (יעד, משך, מרחק)
├── CAddress.h / .cpp           # כתובת
├── CPlaneCrewFactory.h / .cpp  # Factory — יצירת אובייקטים מקלט/קובץ
├── CFlightCompException.h      # מחלקת חריגה אבסטרקטית
├── CCompStringException.h      # חריגה — שגיאות מחרוזת/לוגיקה
├── CCompLimitException.h       # חריגה — אינדקס מחוץ לטווח
└── CCompFileException.h        # חריגה — בעיות קבצים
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

1. **טעינה מקובץ** — קורא נתוני חברת תעופה מ-`Delta.txt` (תופס `CCompFileException` אם הקובץ חסר)
2. **בדיקת חריגות** — מנסה ליצור אובייקטים עם נתונים לא חוקיים כדי להפעיל את כל סוגי החריגות
3. **קלט מהמשתמש** — משתמש ב-`CPlaneCrewFactory` לקלוט מטוסים וצוות
4. **ניהול טיסות** — יוצר טיסות, מקצה מטוסים ואנשי צוות
5. **שמירה לקובץ** — שומר את כל הנתונים חזרה ל-`Delta.txt` ביציאה

</div>

---

<div dir="rtl">

## 👥 כותבים

- **גולן לוי**
- **דנה קפלן**

## 📄 רישיון

הפרויקט תחת רישיון MIT — ראו את קובץ [LICENSE](LICENSE) לפרטים.

</div>
