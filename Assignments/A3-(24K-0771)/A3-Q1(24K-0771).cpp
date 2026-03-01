#include <iostream>
#include <vector>
#include <fstream>
#include <stdexcept>
using namespace std;

class InvalidIDException : public exception {
public:
    const char* what() const noexcept override {
        return "Invalid user ID!";
    }
};

class TransportUser {
protected:
    int id;
    string name;
    bool cardStatus;
    string pickupStop;
public:
    TransportUser(int id, string name, string stop)
        : id(id), name(name), pickupStop(stop), cardStatus(false) {}

    virtual void payFees() = 0;

    void tapCard() {
        if (cardStatus)
            cout << name << ": Card tapped. Attendance marked.\n";
        else
            cout << name << ": Card inactive. Please pay fees.\n";
    }

    string getPickupStop() const { return pickupStop; }
    int getId() const { return id; }
    string getName() const { return name; }

    void activateCard() { cardStatus = true; }
    bool isCardActive() const { return cardStatus; }
};

class Student : public TransportUser {
public:
    Student(int id, string name, string stop)
        : TransportUser(id, name, stop) {}

    void payFees() override {
        cout << "Student " << name << " paid semester fee.\n";
        activateCard();
    }
};

class Teacher : public TransportUser {
public:
    Teacher(int id, string name, string stop)
        : TransportUser(id, name, stop) {}

    void payFees() override {
        cout << "Teacher " << name << " paid monthly fee.\n";
        activateCard();
    }
};

class Stop {
    string name;
    vector<TransportUser*> users;
public:
    Stop(string name) : name(name) {}

    void addUser(TransportUser* user) {
        users.push_back(user);
    }

    void displayUsers() const {
        cout << "Stop: " << name << "\n";
        for (auto user : users)
            cout << "- " << user->getName() << " (ID: " << user->getId() << ")\n";
    }

    string getStopName() const { return name; }
};

class BusRoute {
    int routeId;
    vector<Stop*> stops;
public:
    BusRoute(int id) : routeId(id) {}

    void addStop(Stop* stop) {
        stops.push_back(stop);
    }

    Stop* getStop(string name) {
        for (auto stop : stops)
            if (stop->getStopName() == name)
                return stop;
        return nullptr;
    }

    int getRouteId() const { return routeId; }
};

class TransportSystem {
    vector<TransportUser*> users;
    vector<BusRoute*> routes;
public:
    void registerUser(TransportUser* user) {
        users.push_back(user);
        for (auto route : routes) {
            Stop* stop = route->getStop(user->getPickupStop());
            if (stop) {
                stop->addUser(user);
                break;
            }
        }
    }

    void addRoute(BusRoute* route) {
        routes.push_back(route);
    }

    void addStopToRoute(int routeId, string stopName) {
        for (auto route : routes) {
            if (route->getRouteId() == routeId) {
                route->addStop(new Stop(stopName));
                break;
            }
        }
    }

    void processPayment(int userId) {
        for (auto user : users) {
            if (user->getId() == userId) {
                user->payFees();
                return;
            }
        }
        throw InvalidIDException();
    }

    void markAttendance(int userId) {
        for (auto user : users) {
            if (user->getId() == userId) {
                user->tapCard();
                return;
            }
        }
        throw InvalidIDException();
    }

    void saveToFile(string filename) {
        ofstream file(filename);
        for (auto user : users) {
            file << user->getId() << "," << user->getName() << "," << user->getPickupStop() << "," << user->isCardActive() << "\n";
        }
        file.close();
    }

    void loadFromFile(string filename) {
        ifstream file(filename);
        int id;
        string name, stop;
        bool status;
        while (file >> id) {
            getline(file, name, ',');
            getline(file, stop, ',');
            file >> status;
        }
        file.close();
    }
};


int main() {
    cout << "--- Zaiyan Umer (24k-0771) ---\n\n\n";
    try {
        TransportSystem system;

        system.loadFromFile("transport_data.txt");

        BusRoute* route1 = new BusRoute(101);
        system.addRoute(route1);
        system.addStopToRoute(101, "Main Campus");
        system.addStopToRoute(101, "Science Block");

        Student* student1 = new Student(1, "Alice", "Main Campus");
        Teacher* teacher1 = new Teacher(2, "Mr. Smith", "Science Block");

        system.registerUser(student1);
        system.registerUser(teacher1);

        system.processPayment(1);
        system.processPayment(2);

        system.markAttendance(1);
        system.markAttendance(2);

        system.saveToFile("transport_data.txt");

        cout << "System operations completed successfully.\n";
    } catch (const InvalidIDException& e) {
        cout << "Error: " << e.what() << endl;
    } catch (const exception& e) {
        cout << "An unexpected error occurred: " << e.what() << endl;
    }
    return 0;
}