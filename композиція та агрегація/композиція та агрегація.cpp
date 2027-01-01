#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

class Time {
private:
    int hours, minutes;

public:
    Time() : Time(0, 0) {}

    Time(int h, int m) : hours(0), minutes(0) {
        if (h >= 0 && h <= 23) hours = h;
        if (m >= 0 && m <= 59) minutes = m;
    }

    void print() const {
        if (hours < 10) cout << '0';
        cout << hours << ':';
        if (minutes < 10) cout << '0';
        cout << minutes;
    }

    bool isBefore(const Time& other) const {
        if (hours == other.hours)
            return minutes < other.minutes;

        return hours < other.hours;
    }
};

class AccessCard {
private:
    int number, level;
    bool blocked;

    friend class Employee;

    AccessCard(int n, int l)
        : number(n), level(1), blocked(false) {
        setLevel(l);
    }

public:
    int getLevel() const { return level; }
    int getNumber() const { return number; }
    bool isBlocked() const { return blocked; }

    void block() { blocked = true; }
    void unblock() { blocked = false; }

    void setLevel(int l) {
        if (l >= 1 && l <= 5)
            level = l;
    }
};

class Employee {
private:
    int id;
    char name[64], position[64];
    AccessCard card;

    void copyText(char* dest, const char* source) {
        int i = 0;

        while (source != nullptr && i < 63 && source[i] != '\0') {
            dest[i] = source[i];
            i++;
        }

        dest[i] = '\0';
    }

public:
    Employee(int id_, const char* name_, const char* position_,
        int number, int level)
        : id(id_), card(number, level) {
        copyText(name, name_);
        copyText(position, position_);
    }

    int getId() const { return id; }
    const char* getName() const { return name; }
    AccessCard& getCard() { return card; }

    void print() const {
        cout << id << " " << name << ", " << position
            << ", картка: " << card.getNumber()
            << ", рівень: " << card.getLevel() << endl;
    }
};

class Room {
private:
    int number, minLevel, capacity, count;
    Employee** employees;

public:
    Room(int n, int l, int c)
        : number(n), minLevel(l >= 1 && l <= 5 ? l : 1),
        capacity(c > 0 ? c : 1), count(0) {
        employees = new Employee * [capacity];
    }

    Room(const Room& other)
        : Room(other.number, other.minLevel, other.capacity) {
        count = other.count;

        for (int i = 0; i < count; i++)
            employees[i] = other.employees[i];
    }

    Room& operator=(const Room&) = delete;

    ~Room() {
        delete[] employees;
    }

    int getNumber() const { return number; }
    int getMinLevel() const { return minLevel; }

    bool enter(Employee* e) {
        if (e == nullptr || count == capacity)
            return false;

        for (int i = 0; i < count; i++) {
            if (employees[i]->getId() == e->getId())
                return false;
        }

        employees[count++] = e;
        return true;
    }

    bool leave(int id) {
        for (int i = 0; i < count; i++) {
            if (employees[i]->getId() == id) {
                for (int j = i; j < count - 1; j++)
                    employees[j] = employees[j + 1];

                count--;
                return true;
            }
        }

        return false;
    }

    void printOccupancy() const {
        cout << "Кімната " << number << ": "
            << count << "/" << capacity << endl;

        if (count == 0)
            cout << "Порожньо\n";

        for (int i = 0; i < count; i++)
            cout << "  " << employees[i]->getName() << endl;
    }
};

class LogEntry {
private:
    Time time;
    int employeeId, roomNumber;
    bool allowed;
    const char* reason;

public:
    LogEntry() : LogEntry(Time(), 0, 0, false) {}

    LogEntry(const Time& t, int id, int room, bool result,
        const char* r = nullptr)
        : time(t), employeeId(id), roomNumber(room),
        allowed(result), reason(r) {
    }

    bool isAllowed() const {
        return allowed;
    }

    void print() const {
        cout << "[";
        time.print();

        cout << "] Працівник " << employeeId
            << " -> кімната " << roomNumber << ": "
            << (allowed ? "ДОЗВОЛЕНО" : "ВІДМОВА");

        if (reason != nullptr)
            cout << " (" << reason << ")";

        cout << endl;
    }
};

class Building {
private:
    string name;
    int roomCount;
    Room** rooms;

    int logCapacity, logCount;
    LogEntry* log;

    int employeeCapacity, employeeCount;
    Employee** employees;

    Employee* findEmployee(int id) const {
        for (int i = 0; i < employeeCount; i++) {
            if (employees[i]->getId() == id)
                return employees[i];
        }

        return nullptr;
    }

    Room* findRoom(int number) const {
        for (int i = 0; i < roomCount; i++) {
            if (rooms[i]->getNumber() == number)
                return rooms[i];
        }

        return nullptr;
    }

    void reserveLogEntry() {
        if (logCount < logCapacity)
            return;

        int newCapacity = logCapacity * 2;
        LogEntry* temp = new LogEntry[newCapacity];

        for (int i = 0; i < logCount; i++)
            temp[i] = log[i];

        delete[] log;
        log = temp;
        logCapacity = newCapacity;
    }

public:
    Building(const string& n, int count)
        : name(n), roomCount(count),
        logCapacity(4), logCount(0),
        employeeCapacity(4), employeeCount(0) {

        if (roomCount < 0)
            roomCount = 0;

        rooms = new Room * [roomCount];
        log = new LogEntry[logCapacity];
        employees = new Employee * [employeeCapacity];

        for (int i = 0; i < roomCount; i++) {
            if (i == 0)
                rooms[i] = new Room(101, 1, 2);
            else if (i == 1)
                rooms[i] = new Room(201, 4, 1);
            else if (i == 2)
                rooms[i] = new Room(301, 3, 2);
            else
                rooms[i] = new Room(401 + i - 3, 1, 2);
        }
    }

    Building(const Building& other)
        : name(other.name), roomCount(other.roomCount),
        logCapacity(other.logCapacity), logCount(other.logCount),
        employeeCapacity(other.employeeCapacity),
        employeeCount(other.employeeCount) {

        rooms = new Room * [roomCount];
        log = new LogEntry[logCapacity];
        employees = new Employee * [employeeCapacity];

        for (int i = 0; i < roomCount; i++)
            rooms[i] = new Room(*other.rooms[i]);

        for (int i = 0; i < logCount; i++)
            log[i] = other.log[i];

        for (int i = 0; i < employeeCount; i++)
            employees[i] = other.employees[i];
    }

    Building& operator=(const Building&) = delete;

    ~Building() {
        for (int i = 0; i < roomCount; i++)
            delete rooms[i];

        delete[] rooms;
        delete[] log;
        delete[] employees;
    }

    void registerEmployee(Employee* e) {
        if (e == nullptr || findEmployee(e->getId()) != nullptr)
            return;

        if (employeeCount == employeeCapacity) {
            int newCapacity = employeeCapacity * 2;
            Employee** temp = new Employee * [newCapacity];

            for (int i = 0; i < employeeCount; i++)
                temp[i] = employees[i];

            delete[] employees;
            employees = temp;
            employeeCapacity = newCapacity;
        }

        employees[employeeCount++] = e;
    }

    bool tryEnter(int id, int number, const Time& time) {
        reserveLogEntry();

        Employee* e = findEmployee(id);
        Room* room = findRoom(number);
        const char* reason = nullptr;

        if (e == nullptr)
            reason = "Працівника не знайдено";
        else if (room == nullptr)
            reason = "Кімнату не знайдено";
        else if (e->getCard().isBlocked())
            reason = "Картку заблоковано";
        else if (e->getCard().getLevel() < room->getMinLevel())
            reason = "Недостатній рівень доступу";
        else if (!room->enter(e))
            reason = "Немає місця або вже всередині";

        bool allowed = (reason == nullptr);

        log[logCount++] = LogEntry(time, id, number, allowed, reason);

        return allowed;
    }

    void leave(int id, int number) {
        Room* room = findRoom(number);

        if (room != nullptr)
            room->leave(id);
    }

    void printOccupancy() const {
        cout << "\nЗаповненість будівлі " << name << endl;

        for (int i = 0; i < roomCount; i++)
            rooms[i]->printOccupancy();
    }

    void printLog() const {
        cout << "\nПовний журнал (" << logCount << " записів)\n";

        for (int i = 0; i < logCount; i++)
            log[i].print();
    }

    void printDenied() const {
        cout << "\nЛише відмови\n";

        for (int i = 0; i < logCount; i++) {
            if (!log[i].isAllowed())
                log[i].print();
        }
    }
};

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Employee petrenko(1, "Петренко О.", "Інженер", 501, 1);
    Employee koval(2, "Коваль І.", "Технік", 502, 2);
    Employee melnyk(3, "Мельник А.", "Адміністратор", 503, 4);
    Employee bondar(4, "Бондар М.", "Керівник", 504, 5);

    Building building("Офіс", 3);

    building.registerEmployee(&petrenko);
    building.registerEmployee(&koval);
    building.registerEmployee(&melnyk);
    building.registerEmployee(&bondar);

    building.tryEnter(1, 101, Time(9, 5));
    building.tryEnter(2, 201, Time(9, 12));

    melnyk.getCard().block();
    building.tryEnter(3, 301, Time(9, 20));
    melnyk.getCard().unblock();

    building.tryEnter(3, 201, Time(9, 25));
    building.tryEnter(4, 201, Time(9, 26));
    building.tryEnter(99, 101, Time(9, 27));
    building.tryEnter(1, 101, Time(9, 28));

    building.leave(3, 201);
    building.tryEnter(4, 201, Time(9, 30));

    building.printOccupancy();
    building.printLog();
    building.printDenied();

    {
        Building* temp = new Building("Тимчасова будівля", 1);

        temp->registerEmployee(&petrenko);
        temp->tryEnter(1, 101, Time(9, 40));

        delete temp;
    }

    cout << "\nПрацівник після видалення будівлі\n";
    petrenko.print();

    Building copy(building);
    copy.tryEnter(2, 101, Time(10, 0));

    cout << "\nЖурнал копії\n";
    copy.printLog();

    cout << "\nЖурнал оригіналу\n";
    building.printLog();

  
}