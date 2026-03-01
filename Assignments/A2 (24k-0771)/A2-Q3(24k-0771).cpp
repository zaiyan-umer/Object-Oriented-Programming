#include <bits/stdc++.h>
using namespace std;

class Vehicle{
    protected:
        int id;
        int speed;
        int capacity;
        int engineEfficiency;
        static int totalDeliveries;
    public:
        Vehicle(int id, int s, int cap, int eng) : id(id), speed(s), capacity(cap), engineEfficiency(eng) {}
        virtual void calculateRoute() = 0;
        virtual void deliver(int packageId, bool ifUrgent = 0) = 0;
        friend bool operator==(const Vehicle &v1, const Vehicle &v2);
        // Made this so I could use it for resolution conflict - it was not a requirement ig
        friend Vehicle *operator>(Vehicle &v1, Vehicle &v2);
        static int getTotalDeliveries()
        {
            return totalDeliveries;
        }
};
int Vehicle::totalDeliveries = 0;
bool operator==(const Vehicle &v1, const Vehicle &v2){
    return (v1.id == v2.id) && (v1.speed == v2.speed) && (v1.engineEfficiency == v2.engineEfficiency);
}
Vehicle* operator>(Vehicle &v1, Vehicle &v2){
    Vehicle *best = (v1.speed * v1.capacity * v1.engineEfficiency > v2.speed * v2.capacity * v2.engineEfficiency) ? &v1 : &v2;
    return best;
}

class RamzanDrone : public Vehicle{
public:
    RamzanDrone(int id) : Vehicle(id, 150, 5, 90) {}
        void deliver(int packageId, bool ifUrgent = 0) override {
            totalDeliveries++;
            cout << "Package " << packageId << " is being delivered by Ramzan Drone with urgency: " << (ifUrgent ? "Yes" : "No") << endl;
            if(ifUrgent)
                cout << "Activating high-speed mode for Iftar delivery!" << endl;
        }
        void calculateRoute() override{
            cout << "Drone calculating aerial route" << endl;
        }
};

class RamzanTimeShip : public Vehicle{
public:
    RamzanTimeShip(int id) : Vehicle(id, 500, 10, 80) {}
    void deliver(int packageId, bool ifUrgent = 0) override{
        totalDeliveries++;
        cout << "Package " << packageId << " is being delivered by Ramzan TimeShip with urgency: " << (ifUrgent ? "Yes" : "No") << endl;
        if (ifUrgent)
            cout << "Ensuring historical consistency for sensitive delivery!" << endl;
    }
    void calculateRoute() override{
        cout << "TimeShip verifying historical accuracy" << endl;
    }
};

class RamzanHyperPod : public Vehicle{
public:
    RamzanHyperPod(int id) : Vehicle(id, 300, 50, 85) {}
    void deliver(int packageId, bool ifUrgent = 0) override{
        totalDeliveries++;
        cout << "Package " << packageId << " is being delivered by Ramzan HyperPod with urgency: " << (ifUrgent ? "Yes" : "No") << endl;
    }
    void calculateRoute() override{
        cout << "HyperPod navigating underground tunnel network" << endl;
    }
};

Vehicle* resolveConflict(Vehicle &v1, Vehicle &v2){
    if (v1 == v2){
        cout << "Both vehicles are equal. Assigning randomly!" << endl;
        return rand()%2 ? &v1 : &v2;
    }
    else{
        cout << "Compared vehicle efficiency and selected the best option!" << endl;
        return v1 > v2;
    }
}

int main(){
	cout << "--- Zaiyan Umer (24k-0771) ---\n\n\n";
    RamzanDrone d1(101);
    RamzanTimeShip t1(102);
    RamzanHyperPod h1(103);

    d1.deliver(1000, 1);
    t1.deliver(2000, 1);
    h1.deliver(3000);

    Vehicle* res = resolveConflict(d1, t1);
    res->deliver(4000);
    cout << "Total deliveries: " << Vehicle::getTotalDeliveries() << endl;

    return 0;
}