#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <fstream>
using namespace std;

// ================= Base Class ================= //
class Quiz
{
protected:
    string Name;
    int Age;
    int Score;
    int Total;
    int order[5];

public:
    Quiz()
    {
        Score = 0;
        Total = 0;
    }

    string GetName()
    {
        return Name;
    }

    virtual void Start_Game() = 0; // Polymorphism
    virtual void CheckAnswers() = 0;

    void DisplayScore()
    {
        cout << "\nFinal Score: " << Score << " / " << Total << endl;

        double percentage = (double)Score / Total * 100;
        cout << "Percentage: " << percentage << "%" << endl;

        if (percentage >= 80)
            cout << "Grade: A\n";
        else if (percentage >= 60)
            cout << "Grade: B\n";
        else if (percentage >= 40)
            cout << "Grade: C\n";
        else
            cout << "Grade: Fail\n";
    }

    void ShowBadge()
    {
        double percentage = (double)Score / Total * 100;

        cout << "\n Badge: ";

        if (percentage >= 90)
            cout << "Genius \n";
        else if (percentage >= 75)
            cout << "Expert \n";
        else if (percentage >= 60)
            cout << "Good \n";
        else if (percentage >= 40)
            cout << "Average \n";
        else
            cout << "Try Again \n";
    }
    void SaveResult()
    {
        ofstream file("quiz_history.txt", ios::app);

        double percentage = (double)Score / Total * 100;

        string grade;
        string badge;

        // Grade
        if (percentage >= 80)
            grade = "A";
        else if (percentage >= 60)
            grade = "B";
        else if (percentage >= 40)
            grade = "C";
        else
            grade = "Fail";

        // Badge
        if (percentage >= 90)
            badge = "Genius";
        else if (percentage >= 75)
            badge = "Expert";
        else if (percentage >= 60)
            badge = "Good";
        else if (percentage >= 40)
            badge = "Average";
        else
            badge = "Try Again";

        // Save to file
        file << Name << " "
             << Score << " "
             << Total << " "
             << percentage << " "
             << grade << " "
             << badge << endl;

        file.close();
    }

    void ShowLeaderboard()
    {
        ifstream file("quiz_history.txt");

        string name;
        int score, total;
        double percent;

        struct Player
        {
            string name;
            int score;
            double percent;
            string badge;
        };

        Player players[100];
        int count = 0;

        string grade, badge;

        while (file >> name >> score >> total >> percent >> grade >> badge)
        {
            players[count].name = name;
            players[count].score = score;
            players[count].percent = percent;
            players[count].badge = badge;
            count++;
        }

        file.close();

        // 🔥 SORT (Bubble Sort)
        for (int i = 0; i < count; i++)
        {
            for (int j = 0; j < count - i - 1; j++)
            {
                if (players[j].score < players[j + 1].score)
                {
                    swap(players[j], players[j + 1]);
                }
            }
        }

        cout << "\n========= LEADERBOARD =========\n";
        for (int i = 0; i < count; i++)
        {
            cout << i + 1 << ". " << players[i].name
                 << " | Score: " << players[i].score
                 << " | " << players[i].percent 
                 << " | " << players[i].badge << "\n";
        }
        cout << "================================\n";
    }
    virtual ~Quiz() {}
};

// ================= Easy Level ================= //
class Easy_Game : public Quiz
{
    string questions[5] = {
        "Opposite of Ugly?",
        "Opposite of Fast?",
        "Opposite of Happy?",
        "Opposite of Old?",
        "Opposite of Hot?"};

    string options[5][4] = {
        {"Beautiful", "Pretty", "Handsome", "None"},
        {"Big", "Slow", "Small", "None"},
        {"Sad", "Angry", "Excited", "None"},
        {"Young", "New", "Fresh", "None"},
        {"Warm", "Cool", "Cold", "None"}};

    int answers[5] = {1, 2, 1, 1, 3};

public:
    void Start_Game() override
    {
        Score = 0;
        Total = 5;

        for (int i = 0; i < Total; i++)
        {
            order[i] = i;
        }

        // Shuffle (random order)
        for (int i = 0; i < Total; i++)
        {
            int r = rand() % Total;
            swap(order[i], order[r]);
        }

        cout << "\n--- EASY LEVEL ---\n";
        cout << "Enter your name: ";
        cin.ignore();
        getline(cin, Name);
        cout << "Enter your age: ";
        cin >> Age;

        cout << "\nHello " << Name << "! Let's start Easy level.\n";
        CheckAnswers();
    }

    void CheckAnswers() override
    {
        int timeLimit = 10;
        int ans;
        for (int i = 0; i < Total; i++)
        {
            time_t start = time(0);
            int idx = order[i];

            cout << "\nQ" << i + 1 << ". " << questions[idx] << endl;

            for (int j = 0; j < 4; j++)
                cout << j + 1 << ". " << options[idx][j] << "  ";

            cout << "\nEnter answer: ";
            cin >> ans;

            time_t end = time(0);
            int timeTaken = end - start;

            if (timeTaken > timeLimit)
            {
                cout << "Time's up! ❌ You took " << timeTaken << " seconds\n";
                cout << "Correct answer is option " << answers[idx] << endl;
                continue; // skip scoring
            }

            if (ans == answers[idx])
            {
                cout << "Correct!\n";
                Score++;
            }
            else
            {
                cout << "Incorrect! Correct answer is option " << answers[idx] << endl;
            }
        }
    }

    ~Easy_Game() { cout << "Easy_Game Destructor called\n"; }
};

// ================= Medium Level ================= //
class Medium_Game : public Quiz
{
    string questions[5] = {
        "Sin^2θ + Cos^2θ = ?",
        "Value of tan(45°)?",
        "Sin^2θ is equal to?",
        "√(a^2 + b^2) = ?",
        "Value of cos(90°)?"};

    string options[5][4] = {
        {"1", "0", "Sinθ", "Cosθ"},
        {"0", "1", "Undefined", "Infinity"},
        {"1 - Cos^2θ", "Cos^2θ", "1 + Cos^2θ", "None"},
        {"2sec^2θ", "2csc^2θ", "2tan^2θ", "None"},
        {"0", "1", "Undefined", "None"}};

    int answers[5] = {1, 2, 1, 4, 1};

public:
    void Start_Game() override
    {
        Score = 0;
        Total = 5;

        for (int i = 0; i < Total; i++)
        {
            order[i] = i;
        }

        // Shuffle (random order)
        for (int i = 0; i < Total; i++)
        {
            int r = rand() % Total;
            swap(order[i], order[r]);
        }

        cout << "\n--- MEDIUM LEVEL ---\n";
        cout << "Enter your name: ";
        cin.ignore();
        getline(cin, Name);
        cout << "Enter your age: ";
        cin >> Age;

        cout << "\nHello " << Name << "! Let's start Medium level.\n";
        CheckAnswers();
    }

    void CheckAnswers() override
    {
        int timeLimit = 10;
        int ans;
        for (int i = 0; i < Total; i++)
        {
            time_t start = time(0);
            int idx = order[i];

            cout << "\nQ" << i + 1 << ". " << questions[idx] << endl;

            for (int j = 0; j < 4; j++)
                cout << j + 1 << ". " << options[idx][j] << "  ";

            cout << "\nEnter answer: ";
            cin >> ans;

            time_t end = time(0);
            int timeTaken = end - start;

            if (timeTaken > timeLimit)
            {
                cout << "Time's up! ❌ You took " << timeTaken << " seconds\n";
                cout << "Correct answer is option " << answers[idx] << endl;
                continue; // skip scoring
            }

            if (ans == answers[idx])
            {
                cout << "Correct!\n";
                Score++;
            }
            else
            {
                cout << "Incorrect! Correct answer is option " << answers[idx] << endl;
            }
        }
    }

    ~Medium_Game() { cout << "Medium_Game Destructor called\n"; }
};

// ================= Hard Level ================= //
class Hard_Game : public Quiz
{
    string questions[5] = {
        "Projectile flight path in games depends on?",
        "Force pulling jumping character down?",
        "Momentum in Portal game maintained by?",
        "Smelting iron ore is example of?",
        "Bomb explosion type of reaction?"};

    string options[5][4] = {
        {"Gravity", "Friction", "Parabolic Motion", "None"},
        {"Gravity", "Friction", "Kinetic Energy", "None"},
        {"Conservation of Momentum", "Friction", "Newton's First Law", "None"},
        {"Reduction", "Oxidation", "Combustion", "None"},
        {"Exothermic", "Endothermic", "Combustion", "None"}};

    int answers[5] = {3, 1, 1, 1, 1};

public:
    void Start_Game() override
    {
        Score = 0;
        Total = 5;

        for (int i = 0; i < Total; i++)
        {
            order[i] = i;
        }

        // Shuffle (random order)
        for (int i = 0; i < Total; i++)
        {
            int r = rand() % Total;
            swap(order[i], order[r]);
        }

        cout << "\n--- HARD LEVEL ---\n";
        cout << "Enter your name: ";
        cin.ignore();
        getline(cin, Name);
        cout << "Enter your age: ";
        cin >> Age;

        cout << "\nHello " << Name << "! Let's start Hard level.\n";
        CheckAnswers();
    }

    void CheckAnswers() override
    {
        int timeLimit = 10;
        int ans;
        for (int i = 0; i < Total; i++)
        {
            time_t start = time(0);
            int idx = order[i];

            cout << "\nQ" << i + 1 << ". " << questions[idx] << endl;

            for (int j = 0; j < 4; j++)
                cout << j + 1 << ". " << options[idx][j] << "  ";

            cout << "\nEnter answer: ";
            cin >> ans;

            time_t end = time(0);
            int timeTaken = end - start;

            if (timeTaken > timeLimit)
            {
                cout << "Time's up! ❌ You took " << timeTaken << " seconds\n";
                cout << "Correct answer is option " << answers[idx] << endl;
                continue; // skip scoring
            }

            if (ans == answers[idx])
            {
                cout << "Correct!\n";
                Score++;
            }
            else
            {
                cout << "Incorrect! Correct answer is option " << answers[idx] << endl;
            }
        }
    }

    ~Hard_Game()
    {
        cout << "Hard_Game Destructor called\n";
    }
};

// ================= Main ================= //

int main()
{
    Quiz *game;
    Easy_Game easy;
    Medium_Game medium;
    Hard_Game hard;

    int choice;
    char playAgain;

    srand(time(0)); // already added earlier

    do
    {
        do
        {
            cout << "\n--- QUIZ GAME MENU ---\n";
            cout << "1. Easy\n2. Medium\n3. Hard\n4. Leaderboard\n5. Exit\n";
            cin >> choice;

            switch (choice)
            {
            case 1:
                game = &easy;
                game->Start_Game();
                game->DisplayScore();
                game->SaveResult();
                game->ShowBadge();
                break;

            case 2:
                game = &medium;
                game->Start_Game();
                game->DisplayScore();
                game->SaveResult();
                game->ShowBadge();
                break;

            case 3:
                game = &hard;
                game->Start_Game();
                game->DisplayScore();
                game->SaveResult();
                game->ShowBadge();
                break;

            case 4:
                easy.ShowLeaderboard();
                break;

            default:
                cout << "Invalid choice!\n";
            }

        } while (choice < 1 || choice > 5);

        cout << "\nDo you want to play again? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "\n=====================================\n";
    cout << " Thank you," << game->GetName() << " for playing the Quiz!\n";
    cout << " Thank you for playing the Quiz!\n";
    cout << " Visit again \n";
    cout << "=====================================\n";

    return 0;
}
