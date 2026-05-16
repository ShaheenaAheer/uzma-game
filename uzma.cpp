#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
class Game {
public:
    Game(string name, string description) {
        gameName        = name;
        gameDescription = description;
    }
    virtual ~Game() {}
    virtual void play() = 0;
    virtual void showInstructions() {
        cout << "\n";
        cout << "  " << gameName << "\n";
        cout << "\n";
        cout << gameDescription << "\n";
        cout << "\n";
    }
    string getName() { return gameName; }
protected:
    string gameName;
    string gameDescription;
};
class MissingChallenge : public Game {
public:
    MissingChallenge() : Game(
        "Missing Number / Letter Game",
        "A sequence is shown with one value replaced by '?'.\n"
        "Find the pattern and type the missing value."
    ) {}
    void play() override {
        showInstructions();
        cout << "\nChoose a mode:\n";
        cout << "  1. Missing Number\n";
        cout << "  2. Missing Letter\n";
        cout << "Enter 1 or 2: ";
        int mode;
        cin >> mode;
        if      (mode == 1) playNumbers();
        else if (mode == 2) playLetters();
        else    cout << "Invalid choice. Goodbye.\n";
    }
private:
    void playNumbers() {
        cout << "Missing Number Mode\n";
        cout << "Type 0 to quit.\n";
        int score = 0;
        int total = 0;
        while (true) {
            int start = rand() % 10 + 1;  
            int step  = rand() % 9  + 1;  
            int seq[5];
            for (int i = 0; i < 5; i++) {
                seq[i] = start + i * step;
            }
            int hidePos = rand() % 4 + 1;
            int answer  = seq[hidePos];
            cout << "\nSequence:  ";
            for (int i = 0; i < 5; i++) {
                if (i == hidePos) cout << "?   ";
                else              cout << seq[i] << "   ";
            }
            cout << "\nYour answer: ";
            int userAnswer;
            cin >> userAnswer;
            if (userAnswer == 0) break;
            total++;
            if (userAnswer == answer) {
                cout << "  Correct! Well done!\n";
                score++;
            } else {
                cout << "  Wrong! Answer was: " << answer << "\n";
                cout << "  Hint: starts at " << start
                     << ", each number increases by " << step << "\n";
            }
        }

        cout << "\n--- Game Over ---\n";
        cout << "Your Score: " << score << " / " << total << "\n";
    }
    void playLetters() {
        cout << "\n--- Missing Letter Mode ---\n";
        cout << "Type Z to quit.\n";
        int score = 0;
        int total = 0;
        while (true) {
            char startLetter = 'A' + rand() % 18;
            char seq[5];
            for (int i = 0; i < 5; i++) {
                seq[i] = startLetter + i;
            }
            int  hidePos = rand() % 4 + 1;
            char answer  = seq[hidePos];
            cout << "\nSequence:  ";
            for (int i = 0; i < 5; i++) {
                if (i == hidePos) cout << "?   ";
                else              cout << seq[i] << "   ";
            }
            cout << "\nYour answer: ";
            char userAnswer;
            cin >> userAnswer;
            userAnswer = toupper(userAnswer);  
            if (userAnswer == 'Z' && answer != 'Z') break;
            total++;
            if (userAnswer == answer) {
                cout << "  Correct! Well done!\n";
                score++;
            } else {
                cout << "Wrong! Answer was: " << answer << "\n";
                cout << "Hint: letters go in A, B, C, D.. order\n";
            }
        }
        cout << "\nGame Over\n";
        cout << "Your Score: " << score << " / " << total << "\n";
    }
};
int main() {
    srand(time(0));  
    Game* myGame = new MissingChallenge();
    myGame->play();  
    delete myGame;    
    return 0;
}