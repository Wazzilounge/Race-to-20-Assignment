//Maddox Wazzi-Race to 20 Assignment

#include <iostream>
#include <string>
#include <limits>

// Class specification: Player
class Player {
    std::string name;
    int score;
public:

    Player(const std::string& n, int startScore) : name(n), score(startScore) {}

    // Getter for name.
    const std::string& getName() const { return name; }

    // Getter for score.
    int getScore() const { return score; }
    // Return by const reference vs value.
    // getName() returns a const reference to avoid making a copy of the string
    // and to protect the original data from modification.
    // getScore() returns by value because an int is small, cheap to copy,
    // and safer than exposing a reference.

    bool hasWon(int target) const { return score >= target; }

    void addToScore(int amount) {
        // Why is 'amount' pass-by-value?
        // 'amount' is a small primitive (int), so copying it is very cheap.
        // We also don’t need to change the caller’s variable, so pass-by-value
        // is simpler and avoids any risks
        score += amount;
    }
};

// Required free functions

// Explain how pass-by-reference updates the original object.
// By taking 'who' as Player&, we work directly with the original Player object
// instead of a copy. Any changes we apply (like addToScore) will
// immediately affect the caller’s object outside this function.
void addMove(Player& who, int step) {
    if (step != 1 && step != 2 && step != 3) {
        std::cout << "Invalid move. You may only add 1, 2, or 3.\n";
        return;
    }
    who.addToScore(step);
    std::cout << who.getName() << " adds " << step
              << ". New score = " << who.getScore() << "\n";
}

// What does '*bonusPtr' mean?
// '*bonusPtr' means we are accessing the value stored at the memory
// address the pointer refers to. It gives us the actual integer
// that the pointer points to so we can read it or change it
void useBonus(int* bonusPtr, Player& who) {
    if (bonusPtr == nullptr) {
        std::cout << "No bonus available.\n";
        return;
    }
    if (*bonusPtr <= 0) {
        std::cout << "Your bonus is already used or unavailable.\n";
        return;
    }

    who.addToScore(*bonusPtr);
    std::cout << who.getName() << " uses bonus +" << *bonusPtr
              << ". New score = " << who.getScore() << "\n";

    *bonusPtr = 0;
}

int compStep() {
    static bool flip = false;
    flip = !flip;
    return flip ? 1 : 2;
}

int readIntChoice() {
    int choice;
    while (true) {
        if (std::cin >> choice) {
            return choice;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number from the menu.\n> ";
    }
}

// Game loop
int main()
{
    const int TARGET = 20;

    // Players in game
    Player you("You", 0);
    Player computer("Computer", 0);

    // One-time bonus
    int bonus = 2;

    std::cout << "=== Race to " << TARGET << " ===\n";
    std::cout << "Rules:\n";
    std::cout << "- On your turn, you may add 1, 2, or 3 to your score.\n";
    std::cout << "- You also have a one-time bonus of +2.\n";
    std::cout << "- The computer adds 1 or 2 in a predictable pattern.\n";
    std::cout << "- First to reach or pass " << TARGET << " wins.\n";
    std::cout << "- If both reach/past " << TARGET << " in the SAME ROUND, it's a tie.\n\n";
    std::cout << "- Game ends when someone wins or you choose to quit.\n";

    bool quit = false;

    while (!quit) {
        std::cout << "---------------------------------\n";
        std::cout << you.getName() << ": " << you.getScore()
                  << " | " << computer.getName() << ": " << computer.getScore() << "\n";
        std::cout << "Choose your move:\n";
        std::cout << " 1) Add 1\n";
        std::cout << " 2) Add 2\n";
        std::cout << " 3) Add 3\n";
        std::cout << " 4) Use one-time bonus (+2)\n";
        std::cout << " 5) Quit\n";
        std::cout << "> ";

        int choice = readIntChoice();

        if (choice == 5) {
            quit = true;
            break;
        }

        if (choice >= 1 && choice <= 3) {
            addMove(you, choice);
        } else if (choice == 4) {
            useBonus(&bonus, you);
        } else {
            std::cout << "Invalid menu choice. Make sure your choice is within 1-5.\n";
            continue;
        }

        bool humanHitOrPast = you.hasWon(TARGET);

        if (!quit) {
            int step = compStep();
            addMove(computer, step);
        }

        bool humanWon = you.hasWon(TARGET);
        bool compWon  = computer.hasWon(TARGET);

        if (humanWon && compWon) {
            std::cout << "\n Game Over!!! \n Result: Tie! Both reached " << TARGET << " in the same round.\n";
            break;
        } else if (humanWon) {
            std::cout << "\n Game Over!!! \n Result: You win! \n";
            break;
        } else if (compWon) {
            std::cout << "\n Game Over!!! \n Result: Computer wins!\n";
            break;
        }

    }

    std::cout << "\n Final scores ---> " << you.getName() << ": " << you.getScore()
              << ", " << computer.getName() << ": " << computer.getScore() << "\n";

    std::cout << "Thanks for playing!\n";
    return 0;
}