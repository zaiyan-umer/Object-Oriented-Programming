#include <iostream>
using namespace std;


long hashPass(string pass) {
    long hash = 5381;
    for (int i = 0; i < pass.length(); i++) {
        hash = (hash * 33) + pass[i];
    }
    return hash;
}

class User {
protected:
    string name;
    int id;
    string permissions[5];
    int permissionCount;
    string email;
    long hashedPass;

public:
    User(string n, int id, string e, string p) : name(n), id(id), email(e), permissionCount(0) {
        hashedPass = hashPass(p);
    }

    void addPermission(string p) {
        if (permissionCount < 5) {
            permissions[permissionCount++] = p;
        }
    }

    bool authenticate(string p) {
        return hashedPass == hashPass(p);
    }

    bool checkAccess(string action) {
        for (int i = 0; i < permissionCount; i++) {
            if (permissions[i] == action)
                return true;
        }
        return false;
    }

    virtual void display() const {
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
        cout << "Email : " << email << endl;
        cout << "Permissions : ";
            for (int i = 0; i < permissionCount; i++)
                cout << permissions[i] << " ";
        cout << endl;
    }

    string getName() const {
        return name;
    }

    virtual void accessLab() {
        if (checkAccess("Full Lab Access") || checkAccess("Lab Access") || checkAccess("Manage Students")) {
            cout << name << " has access to the lab" << endl;
        } else {
            cout << name << " does not have access to the lab" << endl;
        }
    }
};

class Student : public User {
protected:
    int assignments[5];

public:
    Student(string n, int id, string e, string p) : User(n, id, e, p) {
        addPermission("submit assignment");
        for (int i = 0; i < 5; i++)
            assignments[i] = 0;
    }

    void submitAssignment(int i) {
        if (i >= 0 && i < 5) {
            assignments[i] = 1;
            cout << name << " submitted Assignment " << i + 1 << endl;
        } else {
            cout << "Invalid index" << endl;
        }
    }

    void display() const override {
        User::display();
        cout << "Assignments:" << endl;
        for (int i = 0; i < 5; i++) {
            cout << i + 1 << ". " << (assignments[i] ? "Submitted" : "Not Submitted") << endl;
        }
    }
};

class TA : public Student {
private:
    Student* assignedStudents[10];
    string projects[2];
    int studentCount;
    int projectCount;

public:
    TA(string n, int id, string e, string p) : Student(n, id, e, p), studentCount(0), projectCount(0) {
        addPermission("View Projects");
        addPermission("Manage Students");
    }

    void assignStudent(Student* student) {
        if (studentCount < 10) {
            assignedStudents[studentCount++] = student;
            cout << student->getName() << " assigned to TA " << name << endl;
        } else {
            cout << name << "'s student limit exceeded" << endl;
        }
    }

    void startProject(string project) {
        if (projectCount < 2) {
            projects[projectCount++] = project;
            cout << name << " started working on project " << project << endl;
        } else {
            cout << name << "'s project limit exceeded" << endl;
        }
    }

    void display() const override {
        User::display();
        cout << "Students Assigned: " << studentCount << endl;
        cout << "Projects: ";
        for (int i = 0; i < projectCount; i++)
            cout << projects[i] << " ";
        cout << endl;
    }
};

class Professor : public User {
public:
    Professor(string n, int id, string e, string p) : User(n, id, e, p) {
        addPermission("Assign Projects");
        addPermission("Full Lab Access");
    }

    void assignProjectToTA(TA* ta, string project) {
        ta->startProject(project);
        cout << name << " assigned project " << project << " to TA " << ta->getName() << endl;
    }

    void display() const override {
        User::display();
        cout << "Role: Professor" << endl;
    }
};

void authenticateAndPerformAction(User* u, string pass, string action) {
    if (u->authenticate(pass)) {
        cout << "Authentication Successful" << endl;
        if (u->checkAccess(action)) {
            cout << "Permission granted for: " << action << endl;
        } else {
            cout << "Permission denied for: " << action << endl;
        }
    } else {
        cout << "Authentication Failed" << endl;
    }
}

int main() {
    cout << "--- Zaiyan Umer (24k-0771) ---\n\n\n";
    Student s1("Ali", 101, "ali@gmail.com", "pass123");
    TA t1("Agha", 102, "agha@gmail.com", "taPass123");
    Professor p1("Dr. Ahmed", 301, "prof1@gmail.com", "profPass123");
    s1.submitAssignment(0);
    s1.submitAssignment(2);
    
    t1.assignStudent(&s1);

    p1.assignProjectToTA(&t1, "AI Research");

    cout << "\n--- Student Info ---" << endl;
    s1.display();

    cout << "\n--- TA Info ---" << endl;
    t1.display();

    cout << "\n--- Professor Info ---" << endl;
    p1.display();

    cout << "\n--- Authentication Tests ---" << endl;
    authenticateAndPerformAction(&s1, "pass123", "submit assignment");
    authenticateAndPerformAction(&t1, "abc", "View Projects");
    authenticateAndPerformAction(&p1, "profPass123", "Assign Projects");

    cout << "\n--- Lab Access Tests ---" << endl;
    s1.accessLab();
    t1.accessLab();
    p1.accessLab();

    return 0;
}
