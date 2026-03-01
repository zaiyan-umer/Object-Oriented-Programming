#include <bits/stdc++.h>
using namespace std;

class User {
private:
    string name;
    int age;
    string licenseType;
    string contactInfo;
    int userId;

public:
    User(string name, int age, string l, string contact, int id)
        : name(name), age(age), licenseType(l), contactInfo(contact), userId(id) {}

    void updateInfo(string name, int age, string l, string contact) {
        this->name = name;
        this->age = age;
        licenseType = l;
        contactInfo = contact;
        cout << "User details updated successfully!\n";
    }

    void displayInfo() {
        cout << "User ID: " << userId << ", Name: " << name << ", Age: " << age
             << ", License: " << licenseType << ", Contact: " << contactInfo << endl;
    }

    string getLicenseType() {
        return licenseType;
    }
};

class Vehicle {
private:
    string model;
    double rental;
    string licenseReq;
    bool isbooked;

public:
    Vehicle(string m, double r, string req) : model(m), rental(r), licenseReq(req), isbooked(false) {}

    void displayVehicle() {
        cout << "Model: " << model << ", Price per day: Rs." << rental
             << ", Required License: " << licenseReq << endl;
    }

    bool checkReq(string userLicense) {
        if (userLicense == "Full") return true;
        if (userLicense == "Intermediate" && (licenseReq == "Intermediate" || licenseReq == "Learner")) return true;
        if (userLicense == "Learner" && licenseReq == "Learner") return true;
        return false;
    }

    bool isBooked() {
        return isbooked;
    }

    void booked(bool status) {
        isbooked = status;
    }

    string getModel() {
        return model;
    }
};

class RentalSystem {
private:
    Vehicle** vehicles;
    int vehicleCount;
    int vehicleCap;

public:
    RentalSystem(int cap = 5) : vehicleCount(0), vehicleCap(cap) {
        vehicles = new Vehicle*[vehicleCap];
    }

    ~RentalSystem() {
        for (int i = 0; i < vehicleCount; i++) {
            delete vehicles[i];
        }
        delete[] vehicles;
    }

    void addVehicle(string model, double rent, string license) {
        if (vehicleCount == vehicleCap) {
            vehicleCap *= 2;
            Vehicle** temp = new Vehicle*[vehicleCap];
            for (int i = 0; i < vehicleCount; i++) {
                temp[i] = vehicles[i];
            }
            delete[] vehicles;
            vehicles = temp;
        }
        vehicles[vehicleCount++] = new Vehicle(model, rent, license);
        cout << "Vehicle added successfully!\n";
    }

    void displayVehicles() {
        cout << "\nAvailable Vehicles:\n";
        for (int i = 0; i < vehicleCount; i++) {
            cout << i + 1 << ". ";
            vehicles[i]->displayVehicle();
        }
    }

    void rentVehicle(User* u) {
        displayVehicles();
        int choice;
        cout << "Enter the number of the vehicle you want to rent: ";
        cin >> choice;

        if (choice < 1 || choice > vehicleCount) {
            cout << "Invalid choice!\n";
            return;
        }

        Vehicle* vehicle = vehicles[choice - 1];

        if (vehicle->isBooked()) {
            cout << "Sorry! The vehicle is already booked.\n";
            return;
        }

        if (vehicle->checkReq(u->getLicenseType())) {
            cout << "Congratulations! You have rented " << vehicle->getModel() << ".\n";
            vehicle->booked(true);
        } else {
            cout << "Sorry! You do not meet the license requirements.\n";
        }
    }
};

int main() {
	cout << "Zaiyan Umer \n24K-0771\n\n\n";
    RentalSystem system;
    User user1("Ali", 25, "Intermediate", "1234567890", 101);
    user1.displayInfo();

    system.addVehicle("Honda Civic", 5000, "Full");
    system.addVehicle("Toyota Corolla", 4500, "Intermediate");
    system.addVehicle("Scooter", 2000, "Learner");

    string model, category;
    double rent;
    string name, licenseType, phone;
    int age;

    while (true) {
        int choice;
        cout << "\n--- Rental System ---\n";
        cout << "1. Add a vehicle\n";
        cout << "2. Rent a vehicle\n";
        cout << "3. Update user info\n";
        cout << "4. Display all vehicles\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter vehicle model: ";
                cin >> model;
            
                cout << "Enter rent per day: ";
                cin >> rent;

                cout << "Enter category (Full/Intermediate/Learner): ";
                cin >> category;

                system.addVehicle(model, rent, category);
                break;

            case 2:
                system.rentVehicle(&user1);
                break;

            case 3:
                cout << "\nEnter new name: ";
                cin >> name;

                cout << "Enter new age: ";
                cin >> age;

                cout << "Enter new license type: ";
                cin >> licenseType;

                cout << "Enter new phone number: ";
                cin >> phone;

                user1.updateInfo(name, age, licenseType, phone);
                user1.displayInfo();
                break;

            case 4:
                system.displayVehicles();
                break;

            default:
                cout << "Invalid Input";
                return 0;
        }
    }

    return 0;
}
