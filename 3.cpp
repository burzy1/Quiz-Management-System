#include <iostream>
using namespace std;

// ================= Base Class ================= //
class Quiz {
protected:
    string Name;
    int Age;
    int Score;
    int Total;

public:
    Quiz() {
        Score = 0;
        Total = 0;
    }

    virtual void Start_Game() = 0; // Polymorphism
    virtual void CheckAnswers() = 0;

    void DisplayScore() {
        cout << "\nFinal Score: " << Score << " / " << Total << endl;
    }

    virtual ~Quiz() {}
};

// ================= Easy Level ================= //
class Easy_Game : public Quiz {
    string questions[5] = {
        "Opposite of Ugly?",
        "Opposite of Fast?",
        "Opposite of Happy?",
        "Opposite of Old?",
        "Opposite of Hot?"
    };

    string options[5][4] = {
        {"Beautiful","Pretty","Handsome","None"},
        {"Big","Slow","Small","None"},
        {"Sad","Angry","Excited","None"},
        {"Young","New","Fresh","None"},
        {"Warm","Cool","Cold","None"}
    };

    int answers[5] = {1,2,1,1,3};

public:
    void Start_Game() override {
        Score = 0;
        Total = 5;

        cout << "\n--- EASY LEVEL ---\n";
        cout << "Enter your name: ";
        cin.ignore();
        getline(cin, Name);
        cout << "Enter your age: ";
        cin >> Age;

        cout << "\nHello " << Name << "! Let's start Easy level.\n";
        CheckAnswers();
    }

    void CheckAnswers() override {
        int ans;
        for(int i=0; i<Total; i++) {
            cout << "\nQ" << i+1 << ". " << questions[i] << endl;
            for(int j=0; j<4; j++)
                cout << j+1 << ". " << options[i][j] << "  ";
            cout << "\nEnter answer: ";
            cin >> ans;

            if(ans == answers[i]){
                cout << "Correct!\n";
                Score++;
            } else {
                cout << "Incorrect! Correct answer is option " << answers[i] << endl;
            }
        }
    }

    ~Easy_Game() { cout << "Easy_Game Destructor called\n"; }
};

// ================= Medium Level ================= //
class Medium_Game : public Quiz {
    string questions[5] = {
        "Sin^2θ + Cos^2θ = ?",
        "Value of tan(45°)?",
        "Sin^2θ is equal to?",
        "√(a^2 + b^2) = ?",
        "Value of cos(90°)?"
    };

    string options[5][4] = {
        {"1","0","Sinθ","Cosθ"},
        {"0","1","Undefined","Infinity"},
        {"1 - Cos^2θ","Cos^2θ","1 + Cos^2θ","None"},
        {"2sec^2θ","2csc^2θ","2tan^2θ","None"},
        {"0","1","Undefined","None"}
    };

    int answers[5] = {1,2,1,4,1};

public:
    void Start_Game() override {
        Score = 0;
        Total = 5;

        cout << "\n--- MEDIUM LEVEL ---\n";
        cout << "Enter your name: ";
        cin.ignore();
        getline(cin, Name);
        cout << "Enter your age: ";
        cin >> Age;

        cout << "\nHello " << Name << "! Let's start Medium level.\n";
        CheckAnswers();
    }

    void CheckAnswers() override {
        int ans;
        for(int i=0; i<Total; i++) {
            cout << "\nQ" << i+1 << ". " << questions[i] << endl;
            for(int j=0; j<4; j++)
                cout << j+1 << ". " << options[i][j] << "  ";
            cout << "\nEnter answer: ";
            cin >> ans;

            if(ans == answers[i]){
                cout << "Correct!\n";
                Score++;
            } else {
                cout << "Incorrect! Correct answer is option " << answers[i] << endl;
            }
        }
    }

    ~Medium_Game() { cout << "Medium_Game Destructor called\n"; }
};

// ================= Hard Level ================= //
class Hard_Game : public Quiz {
    string questions[5] = {
        "Projectile flight path in games depends on?",
        "Force pulling jumping character down?",
        "Momentum in Portal game maintained by?",
        "Smelting iron ore is example of?",
        "Bomb explosion type of reaction?"
    };

    string options[5][4] = {
        {"Gravity","Friction","Parabolic Motion","None"},
        {"Gravity","Friction","Kinetic Energy","None"},
        {"Conservation of Momentum","Friction","Newton's First Law","None"},
        {"Reduction","Oxidation","Combustion","None"},
        {"Exothermic","Endothermic","Combustion","None"}
    };

    int answers[5] = {3,1,1,1,1};

public:
    void Start_Game() override {
        Score = 0;
        Total = 5;

        cout << "\n--- HARD LEVEL ---\n";
        cout << "Enter your name: ";
        cin.ignore();
        getline(cin, Name);
        cout << "Enter your age: ";
        cin >> Age;

        cout << "\nHello " << Name << "! Let's start Hard level.\n";
        CheckAnswers();
    }

    void CheckAnswers() override {
        int ans;
        for(int i=0; i<Total; i++) {
            cout << "\nQ" << i+1 << ". " << questions[i] << endl;
            for(int j=0; j<4; j++)
                cout << j+1 << ". " << options[i][j] << "  ";
            cout << "\nEnter answer: ";
            cin >> ans;

            if(ans == answers[i]){
                cout << "Correct!\n";
                Score++;
            } else {
                cout << "Incorrect! Correct answer is option " << answers[i] << endl;
            }
        }
    }

    ~Hard_Game() { cout << "Hard_Game Destructor called\n"; }
};

// ================= Main ================= //
int main() {
    Quiz* game;
    Easy_Game easy;
    Medium_Game medium;
    Hard_Game hard;

    int choice;
    do {
        cout << "\n--- QUIZ GAME MENU ---\n";
        cout << "1. Easy\n2. Medium\n3. Hard\n4. Exit\nEnter your choice: ";
        cin >> choice;

        switch(choice){
            case 1:
                game = &easy;
                game->Start_Game();
                game->DisplayScore();
                break;
            case 2:
                game = &medium;
                game->Start_Game();
                game->DisplayScore();
                break;
            case 3:
                game = &hard;
                game->Start_Game();
                game->DisplayScore();
                break;
            case 4:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }

    } while(choice != 4);

    return 0;
}