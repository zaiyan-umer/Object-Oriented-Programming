#include <iostream>
#include <string>
using namespace std;

class Skill{
private:
    int skillId;
    string name;
    string description;

public:
    Skill(int id = 0, string name = "abc", string desc = "Null")
        : skillId(id), name(name), description(desc) {};

    void showSkillDetails(){
        cout << "Skill ID: " << skillId << endl;
        cout << "Name: " << name << endl;
        cout << "Description: " << description << endl;
    }

    void updateSkillDescription(string newDescription){
        this->description = newDescription;
    }

    int getSkillId(){
        return skillId;
    }

    string getName(){
        return name;
    }

    string getDescription(){
        return description;
    }
};

class Sport{
private:
    int sportId;
    string name;
    string description;
    Skill** requiredSkills;
    int skillSize;
    int skillCap;

public:
    Sport(int id = 0, string name = "abc", string desc = "Null")
        : sportId(id), name(name), description(desc), skillSize(0), skillCap(5) {
            requiredSkills = new Skill*[skillCap];
        }

    ~Sport(){
        for(int i = 0; i < skillSize; i++){
            delete requiredSkills[i];
        }
        delete[] requiredSkills;
    }

    void addSkill(Skill *s){
        if(skillSize == skillCap){
            skillCap *= 2;
            Skill** temp = new Skill* [skillCap];
            for (int i = 0; i < skillSize; i++){
                temp[i] = requiredSkills[i];
            }
            delete[] requiredSkills;
            requiredSkills = temp;
        }
        requiredSkills[skillSize++] = s;
        cout << s->getName() << " added to the sport list" << endl;
    }

    void removeSkill(Skill *s){
        for (int i = 0; i < skillSize; i++){
            if (requiredSkills[i]->getName() == s->getName()){
                delete requiredSkills[i];
                for(int j = i; j < skillSize - 1; j++){
                    requiredSkills[j] = requiredSkills[j + 1];
                }
                skillSize--;
                cout << s->getName() << " removed from the list" << endl;
            }
        }
    }
    int getSportId(){
        return sportId;
    }
    string getName(){
        return name;
    }
    string getDescription(){
        return description;
    }
};
class Mentor;

class Student{
private:
    int studentId;
    string name;
    int age;
    Sport **sportsInterests;
    int sportSize;
    int sportCap;
    Mentor *mentorAssigned;

public:
    Student(int id = 0, string name = "abc", int age = 0) : studentId(id), name(name), age(age), mentorAssigned(nullptr), sportSize(0), sportCap(5) {
        sportsInterests = new Sport* [sportCap];
    };
    ~Student(){
        for (int i = 0; i < sportSize; i++){
            delete sportsInterests[i];
        }
        delete[] sportsInterests;
    }

    void registerForMentor(Mentor *m);

    void viewMentorDetails();

    void updateSportsInterest(Sport *s){
        if(sportSize == sportCap){
            sportCap *= 2;
            Sport** temp = new Sport*[sportCap];
            for (int i = 0; i < sportSize; i++){
                temp[i] = sportsInterests[i];
            }
            delete[] sportsInterests;
            sportsInterests = temp;
        }
        sportsInterests[sportSize++] = s;
    }

    string getName(){
        return name;
    }

    int getId(){
        return studentId;
    }

    int getAge(){
        return age;
    }
};

class Mentor{
private:
    int mentorId;
    string name;
    int maxLearners;
    Sport **sportsExpertise;
    int sportSize;
    int sportCap;
    Student **assignedLearners;
    int learnerSize;
    int learnerCap;

public:
    Mentor(int id = 0, string name = "abc", int lim = 5)
        : mentorId(id), name(name), maxLearners(lim), sportSize(0), learnerSize(0), sportCap(5), learnerCap(5) {
            sportsExpertise = new Sport* [sportCap];
            assignedLearners = new Student* [learnerCap];
        }

        ~Mentor()
        {
            for (int i = 0; i < sportSize; ++i)
            {
                delete sportsExpertise[i];
            }
            delete[] sportsExpertise;

            for (int i = 0; i < learnerSize; ++i)
            {
                delete assignedLearners[i];
            }
            delete[] assignedLearners;
        }

    void assignLearner(Student *s){
        if (learnerSize < maxLearners){
            if(learnerSize == learnerCap){
                learnerCap *= 2;
                Student** temp = new Student* [learnerCap];
                for(int i = 0; i < learnerSize; i++){
                    temp[i] = assignedLearners[i];
                }
                delete[] assignedLearners;
                assignedLearners = temp;
            }
            assignedLearners[learnerSize++] = s;
            cout << s->getName() << " assigned to mentor " << name << endl;
        }
        else
            cout << "Mentor's list is already full." << endl;
    }
    void removeLearner(Student *s){
        for (int i = 0; i < learnerSize; i++){
            if (assignedLearners[i]->getId() == s->getId()){
                for(int j = i; j < learnerSize - 1; j++){
                    assignedLearners[j] = assignedLearners[j + 1];
                }
                learnerSize--;
                cout << s->getName() << " removed from mentor " << name << endl;
                return;
            }
        }
        cout << "No such student found." << endl;
    }

    void setMaxLim(int lim){
        maxLearners = lim;
    }

    void provideGuidance(){
        cout << name << " is providing guidance" << endl;
    }

    void addSportExpertise(Sport *s){
        if(sportSize == sportCap){
            sportCap *= 2;
            Sport** temp = new Sport* [sportCap];
            for (int i = 0; i < sportSize; i++){
                temp[i] = sportsExpertise[i];
            }
            delete[] sportsExpertise;
            temp = sportsExpertise;
        }
        sportsExpertise[sportSize++] = s;
        cout << "Sport Expertise added!" << endl;
    }

    void viewLearners(){
        cout << "Learner's list for mentor " << name << ": " << endl;
        for (int i = 0; i < learnerSize; i++){
            cout << (i + 1) << ". " << assignedLearners[i]->getName() << endl;
        }
    }

    int getId(){
        return mentorId;
    }

    int get_maxLearners(){
        return maxLearners;
    }

    int get_learners_count(){
        return learnerSize;
    }

    string getName(){
        return name;
    }

    void showDetails(){
        cout << "Name: " << name << endl;
        cout << "Mentor ID: " << mentorId << endl;
        cout << "Expertise: " << endl;
        for (int i = 0; i < sportSize; i++){
            cout << "\tName: " << sportsExpertise[i]->getName() << endl;
            cout << "\tSport ID: " << sportsExpertise[i]->getSportId() << endl;
            cout << "\tDescription: " << sportsExpertise[i]->getDescription() << endl;
        }
    }
};

void Student::registerForMentor(Mentor *m){
    if (m->get_learners_count() < m->get_maxLearners()){
        this->mentorAssigned = m;
        m->assignLearner(this);
        cout << name << " successfully registered for mentor " << m->getName() << endl;
    }
    else
        cout << m->getName() << " is at full capacity. Unable to register.";
}

void Student::viewMentorDetails(){
    if (mentorAssigned){
        cout << "Showing mentor details for student " << name << ": " << endl;
        mentorAssigned->showDetails();
    }
    else
        cout << "Student " << name << " has no mentor assigned" << endl;
}

int main(){
	cout << "Zaiyan Umer \n24K-0771\n\n\n";
    Skill fighting(1, "fighting", "Skills and tactics");
    Skill punching(2, "punching", "Accuracy and power");

    Sport boxing(1, "Boxing", "A 1v1 fighting sport");
    boxing.addSkill(&fighting);
    boxing.addSkill(&punching);

    Student saad(101, "Saad", 20);
    Student ali(102, "Ali", 21);

    Mentor zaiyan(201, "Zaiyan", 3);
    zaiyan.addSportExpertise(&boxing);
    
    saad.registerForMentor(&zaiyan);
    
    ali.registerForMentor(&zaiyan);

    saad.viewMentorDetails();

    saad.updateSportsInterest(&boxing);

    zaiyan.viewLearners();

    zaiyan.provideGuidance();

    zaiyan.removeLearner(&saad);
    
    zaiyan.viewLearners();

    return 0;
}