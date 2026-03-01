#include <bits/stdc++.h>
using namespace std;

class Ghost {
protected:
    string name;
    int scareLevel;

public:
    Ghost(string n) : name(n) {
        scareLevel = (rand() % 10) + 1;
    }
    virtual void haunt() const{
        cout << name << " is haunting you with a scare level of " << scareLevel << endl;
    }

    int getScareLevel() const { return scareLevel; }
    string getName() const { return name; }
    
    friend void operator<<(ostream& cout, const Ghost& g) {
        cout << "Ghost played by: " << g.name << ", Scare Level: " << g.scareLevel << endl;
    }

    Ghost* operator+(const Ghost &g)
    {
        Ghost *merged = new Ghost(getName() + " + " + g.getName());
        merged->setScareLevel(getScareLevel() + g.getScareLevel());
        return merged;
    }

    void setScareLevel(int level) {
        scareLevel = level;
    }

    virtual ~Ghost() {}
};

class Poltergeist : virtual public Ghost {
public:
    Poltergeist(string n) : Ghost(n) {}
    void haunt() const override {
        cout << name << " (Poltergeist) moves objects" << endl;
    }
};

class Banshee : virtual public Ghost{
public:
    Banshee(string n) : Ghost(n) {}
    void haunt() const override {
        cout << name << " (Banshee) screams" << endl;
    }
};

class ShadowGhost : virtual public Ghost{
public:
    ShadowGhost(string n) : Ghost(n) {}
    void haunt() const override {
        cout << name << " (Shadow Ghost) whispers creepily" << endl;
    }
};

class ShadowPoltergeist : public Poltergeist, public ShadowGhost {
public:
    ShadowPoltergeist(string n) : Ghost(n), Poltergeist(n), ShadowGhost(n) {}

    void haunt() const override {
        Poltergeist::haunt();
        ShadowGhost::haunt();
    }
};

class Visitor {
    string name;
    int bravery;
public:
    Visitor(string n, int b) : name(n), bravery(b) {}
    void react(int scareLevel) const {
        if (scareLevel < bravery - 2) {
            cout << name << " laughs at the ghost" << endl;
        } else if (scareLevel > bravery + 2) {
            cout << name << " screams and runs away" << endl;
        } else {
            cout << name << " looks shaken" << endl;
        }
    }
    int getBravery() const { return bravery; }
};

class HauntedHouse {
    string name;
    Ghost* ghosts[5];
    int ghostCount;
public:
    HauntedHouse(string n) : name(n), ghostCount(0) {}
    
    void addGhost(Ghost* g) {
        if (ghostCount < 5) ghosts[ghostCount++] = g;
        else
            cout << "House is full" << endl;
    }

    void simulateHaunting() const {
        cout << "Welcome to " << name << endl;
        for (int i = 0; i < ghostCount; i++) {
            ghosts[i]->haunt();
        }
    }
    int getGhostCount() const{
        return ghostCount;
    }

    string getName() const { return name; }

    Ghost* getGhost(int index) const {
        if (index >= 0 && index < ghostCount) {
            return ghosts[index];
        }
        return nullptr;
    }
};

void visit(Visitor visitors[], int visitorCount, HauntedHouse& house) {
    cout << "Visitors enter " << house.getName() << endl;
    house.simulateHaunting();
    for (int i = 0; i < visitorCount; i++)
    {
        for (int j = 0; j < house.getGhostCount(); j++){
            visitors[i].react(house.getGhost(j)->getScareLevel());
        }
    }
    cout << "--- End of Visit ---\n" << endl;
}

int main() {
	cout << "--- Zaiyan Umer (24k-0771) ---\n\n\n";
    HauntedHouse house1("Haunted House");
    house1.addGhost(new Poltergeist("Yahya"));
    house1.addGhost(new Banshee("Bilal"));
    house1.addGhost(new ShadowGhost("Zaiyan"));

    HauntedHouse house2("Ghost House");
    house2.addGhost(new ShadowPoltergeist("Danish"));
    house2.addGhost(new Banshee("Ashar"));
    house2.addGhost(new Poltergeist("Qaim"));

    Ghost *ghost1 = house1.getGhost(0);
    Ghost *ghost2 = house1.getGhost(1);

    Ghost *mergedGhost = *ghost1 + *ghost2;
    cout << "New Merged Ghost: " << *mergedGhost;
    house1.addGhost(mergedGhost);

    Visitor visitors[] = {
        Visitor("Shahid", 2), Visitor("Ali", 6), Visitor("Ahmed", 9)
    };
    int visitorCount = 3;

    visit(visitors, visitorCount, house1);
    visit(visitors, visitorCount, house2);

    return 0;
}
