#include <bits/stdc++.h>
using namespace std;

class TransportUser {
protected:
    int id;
    string name;
    bool cardStatus;
    string pickupStop;
public:
    TransportUser(int id, string n, string stop) : id(id), name(n), cardStatus(false), pickupStop(stop) {}
    virtual void payFees() = 0;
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

class Student : public TransportUser {
public:
    Student(int id, string n, string stop) : TransportUser(id, n, stop) {}
    void payFees() override {
        cardStatus = true;
        cout << "Student " << name << " paid their semester transport fee!" << endl;
    }
};

class Teacher : public TransportUser {
public:
    Teacher(int id, string n, string stop) : TransportUser(id, n, stop) {}
    void payFees() override {
        cardStatus = true;
        cout << "Teacher " << name << " paid their monthly transport fee!" << endl;
    }
};

class Stop {
private:
    string name;
    TransportUser** users;
    int userCap;
    int userCount;
public:
    Stop(string name) : name(name), userCount(0), userCap(5) {
        users = new TransportUser*[userCap];
    }
    ~Stop() {
        delete[] users;
    }

    void addUser(TransportUser* user) {
        if (userCount == userCap) {
            userCap *= 2;
            TransportUser** temp = new TransportUser*[userCap];
            for (int i = 0; i < userCount; i++) {
                temp[i] = users[i];
            }
            delete[] users;
            users = temp;
        }
        users[userCount++] = user;
    }

    string getStopName() const { return name; }

    void displayUsers() const {
        cout << "--- Users for stop " << name << ": " << endl;
        for (int i = 0; i < userCount; i++) {
            cout << "Name: " << users[i]->getName() << endl;
        }
    }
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
    TransportUser** users;
    int userCount;
    int userCap;
    BusRoute** routes;
    int routeCount;
    int routeCap;
public:
    TransportSystem() : userCount(0), routeCount(0), userCap(10), routeCap(5) {
        users = new TransportUser*[userCap];
        routes = new BusRoute*[routeCap];
    }

    ~TransportSystem() {
        for (int i = 0; i < userCount; i++) {
            delete users[i];
        }
        delete[] users;

        for (int i = 0; i < routeCount; i++) {
            delete routes[i];
        }
        delete[] routes;
    }

    void registerUser(TransportUser* user) {
        if (userCount == userCap) {
            userCap *= 2;
            TransportUser** temp = new TransportUser*[userCap];
            for (int i = 0; i < userCount; i++) temp[i] = users[i];
            delete[] users;
            users = temp;
        }
        users[userCount++] = user;

        for (int i = 0; i < routeCount; i++) {
            Stop* stopPtr = routes[i]->getStop(user->getPickupStop());
            if (stopPtr) {
                stopPtr->addUser(user);
                cout << user->getName() << " assigned to stop " << user->getPickupStop() << "\n";
                return;
            }
        }
        cout << "No available stop found for " << user->getPickupStop() << "\n";
    }

    void addRoute(BusRoute* route) {
        if (routeCount == routeCap) {
            routeCap *= 2;
            BusRoute** temp = new BusRoute*[routeCap];
            for (int i = 0; i < routeCount; i++) temp[i] = routes[i];
            delete[] routes;
            routes = temp;
        }
        routes[routeCount++] = route;
    }

    void addStopToRoute(int routeId, string stopName) {
        for (int i = 0; i < routeCount; i++) {
            if (routes[i]->getStop(stopName) == nullptr) {
                routes[i]->addStop(new Stop(stopName));
                cout << "Stop " << stopName << " added to route " << routeId << "\n";
                return;
            }
        }
        cout << "Route not found!" << endl;
    }

    void processPayment(int id) {
        for (int i = 0; i < userCount; i++) {
            if (id == users[i]->getId()) {
                users[i]->payFees();
                return;
            }
        }
        cout << "No user found" << endl;
    }

    void markAttendance(int id) {
        for (int i = 0; i < userCount; i++) {
            if (id == users[i]->getId()) {
                users[i]->tapCard();
                return;
            }
        }
        cout << "No user found" << endl;
    }
};

int main() {
    cout << "--- Zaiyan Umer (24k-0771) ---\n\n\n";
    TransportSystem system;

    BusRoute* route1 = new BusRoute(1);
    system.addRoute(route1);

    system.addStopToRoute(1, "A");
    system.addStopToRoute(1, "B");

    TransportUser* s1 = new Student(101, "Ali", "A");
    TransportUser* t1 = new Teacher(201, "Dr. Ahmed", "B");

    system.registerUser(s1);
    system.registerUser(t1);

    system.processPayment(101);
    system.processPayment(201);
    system.markAttendance(101);
    system.markAttendance(201);

    Stop* stopA = route1->getStop("A");
    Stop* stopB = route1->getStop("B");

    if (stopA) stopA->displayUsers();
    if (stopB) stopB->displayUsers();

    return 0;
}
