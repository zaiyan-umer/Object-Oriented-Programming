#include <bits/stdc++.h>
using namespace std;

class Student {
private:
    int id;
    string name;
    bool cardStatus;
    string pickupStop;
public:
    Student(int id, string n, string stop) : id(id), name(n), cardStatus(false), pickupStop(stop) {}
    
    void payFees() {
        cardStatus = true;
        cout << "Transport card activated for " << name << "!" << endl;
    }
    
    void tapCard() {
        if (cardStatus)
            cout << "Attendance recorded for " << name << endl;
        else
            cout << name << " has an inactive card" << endl;
    }
    
    string getPickupStop() const { return pickupStop; }
    int getId() const { return id; }
    string getName() const { return name; }
};

class Stop {
private:
    string name;
    Student** students;
    int studentCap;
    int studentCount;
public:
    Stop(string name) : name(name), studentCount(0), studentCap(5) {
        students = new Student*[studentCap];
    }
    ~Stop() {
        delete[] students;
    }
    void assignStudent(Student* s) {
        if (studentCount == studentCap) {
            studentCap *= 2;
            Student** temp = new Student*[studentCap];
            for (int i = 0; i < studentCount; i++) {
                temp[i] = students[i];
            }
            delete[] students;
            students = temp;
        }
        students[studentCount++] = s;
    }
    
    string getStopName() const { return name; }
};

class BusRoute {
private:
    int routeId;
    Stop** stops;
    int stopCount;
    int stopCap;
public:
    BusRoute(int id) : routeId(id), stopCount(0), stopCap(5) {
        stops = new Stop*[stopCap];
    }
    ~BusRoute() {
        for (int i = 0; i < stopCount; i++) {
            delete stops[i];
        }
        delete[] stops;
    }
    
    void addStop(Stop* s) {
        if (stopCount == stopCap) {
            stopCap *= 2;
            Stop** temp = new Stop*[stopCap];
            for (int i = 0; i < stopCount; i++) {
                temp[i] = stops[i];
            }
            delete[] stops;
            stops = temp;
        }
        stops[stopCount++] = s;
    }
    
    Stop* getStop(string name) {
        for (int i = 0; i < stopCount; i++) {
            if (stops[i]->getStopName() == name)
                return stops[i];
        }
        return nullptr;
    }
};

class TransportSystem {
private:
    Student** students;
    int studentCount;
    int studentCap;
    BusRoute** routes;
    int routeCount;
    int routeCap;
public:
    TransportSystem() : studentCount(0), routeCount(0), studentCap(10), routeCap(5) {
        students = new Student*[studentCap];
        routes = new BusRoute*[routeCap];
    }
    ~TransportSystem() {
        for (int i = 0; i < studentCount; i++) {
            delete students[i];
        }
        delete[] students;
        
        for (int i = 0; i < routeCount; i++) {
            delete routes[i];
        }
        delete[] routes;
    }
    
    void registerStudent(string name, int id, string stop) {
        if (studentCount == studentCap) {
            studentCap *= 2;
            Student** temp = new Student*[studentCap];
            for (int i = 0; i < studentCount; i++) temp[i] = students[i];
            delete[] students;
            students = temp;
        }

        students[studentCount] = new Student(id, name, stop);
        Student* s = students[studentCount++];
        
        for (int i = 0; i < routeCount; i++) {
            Stop* stopPtr = routes[i]->getStop(stop);
            if (stopPtr) {
                stopPtr->assignStudent(s);
                cout << "Student " << name << " assigned to " << stop << "\n";
                return;
            }
        }
        cout << "No available stop found for " << stop << "\n";
    }
    
    void addRoute(int id) {
        if (routeCount == routeCap) {
            routeCap *= 2;
            BusRoute** temp = new BusRoute*[routeCap];
            for (int i = 0; i < routeCount; i++) temp[i] = routes[i];
            delete[] routes;
            routes = temp;
        }
        routes[routeCount++] = new BusRoute(id);
    }
    
    void addStopToRoute(int routeId, string stop) {
        for (int i = 0; i < routeCount; i++) {
            if (routes[i]->getStop(stop) == nullptr) {
                routes[i]->addStop(new Stop(stop));
                cout << "Stop " << stop << " added to route " << routeId << "\n";
                return;
            }
        }
        cout << "Route not found!" << endl;
    }
    
    void processPayment(int id) {
        for (int i = 0; i < studentCount; i++) {
            if (id == students[i]->getId()) {
                students[i]->payFees();
                return;
            }
        }
        cout << "No student found" << endl;
    }
    
    void markAttendance(int id) {
        for (int i = 0; i < studentCount; i++) {
            if (id == students[i]->getId()) {
                students[i]->tapCard();
                return;
            }
        }
        cout << "No student found" << endl;
    }
};

int main() {
	cout << "Zaiyan Umer \n24K-0771\n\n\n";
    TransportSystem system;
    system.addRoute(1);
    system.addStopToRoute(1, "A");
    system.addStopToRoute(1, "B");

    system.registerStudent("Ali", 101, "A");
    system.registerStudent("Sara", 102, "B");
    
    system.processPayment(101);
    system.markAttendance(101);
    system.markAttendance(102);
    return 0;
}
