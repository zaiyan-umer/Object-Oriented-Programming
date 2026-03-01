#include <iostream>
#include <string.h>
using namespace std;

class Robot{
    private:
        string name;
        int hits;
    public:
        Robot(string name) : name(name), hits(0){}

        void hitBall(int &ballX, int &ballY, const string &direction){
            if (direction == "up")
                ballY++;
            else if (direction == "down")
                ballY--;
            else if (direction == "left")
                ballX--;
            else if (direction == "right")
                ballX++;
            hits++;
        }
        int getHits() const{
            return hits;
        }
};

class Ball{
    private:
        int x;
        int y;
    public:
        Ball() : x(0), y(0){}

        void startFromZero() {
            x = 0;
            y = 0;
        }

        int getX() {
            return x;
        }

        int getY() {
            return y;
        }

        void move(int dx, int dy) {
            x += dx;
            y += dy;
        }

        void getPosition() const {
            cout << "Ball position: (" << x << ", " << y << ")" << endl;
        }
};

class Goal{
    private:
        int x;
        int y;
    public:
    Goal() : x(3), y(3){}
    bool isGoalReached(int ballX, int ballY){
        return (ballX == x && ballY == y);
    }
};

class Team{
    private:
        string name;
        Robot *robot;

    public:
        Team(string name, string robotName) : name(name){
            robot = new Robot(robotName);
        }
        ~Team(){
            delete robot;
        }
        Robot *getRobot() const { return robot; }
        string getTeamName() const { return name; }
};

class Game{
    private:
        Team* t1;
        Team* t2;
        Ball* ball;
        Goal* goal;

    public:
        Game(){
            t1 = new Team("Team A", "Robot A");
            t2 = new Team("Team B", "Robot B");
            goal = new Goal();
            ball = new Ball();
        }
        ~Game(){
            delete t1;
            delete t2;
            delete goal;
            delete ball;
        }

    void startGame(){
        cout << "--- Game started ---" << endl;
        play(t1);
        int t1Hits = t1->getRobot()->getHits();
        ball->startFromZero();
        play(t2);
        int t2Hits = t2->getRobot()->getHits();
        declareWinner(t1Hits, t2Hits);
    }

    void play(Team *team)
    {
        Robot *robot = team->getRobot();
        string dir;

        while (!goal->isGoalReached(ball->getX(), ball->getY())){
            cout << team->getTeamName() << " - Enter direction (up, down, left, right): ";
            cin >> dir;

            int x = ball->getX();
            int y = ball->getY();
            robot->hitBall(x, y, dir);
            ball->move(x - ball->getX(), y - ball->getY());

            cout << "Ball's Position: " << ball->getX() << ", " << ball->getY() << endl;
        }
    }

    void declareWinner(int h1, int h2){
        cout << "Team A hits: " << h1 << endl;
        cout << "Team B hits: " << h2 << endl;
        if (h1 < h2)
            cout << "Team A wins!" << endl;
        else if (h2 < h1)
            cout << "Team B wins!" << endl;
        else
            cout << "It's a tie!" << endl;
    }
};

int main(){
	cout << "Zaiyan Umer \n24K-0771\n\n\n";
    Game game;
    game.startGame();
    return 0;
}