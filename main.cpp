//
// Created by renz_ on 9/8/2025.
//// main.cpp
#include <iostream>
#include <string>
#include <limits>

class Player {
private:
    std::string name;
    int score;

public:
    Player(const std::string& n, int startScore) : name(n), score(startScore) {}

    // Getter: return by const reference to avoid copying the string
    // and to prevent the caller from modifying it.
    const std::string& getName() const { return name; }

    int getScore() const { return score; }

    bool hasWon(int target) const { return score >= target; }

    void addToScore(int amount) {
        // amount is pass-by-value: this function receives its own copy,
        // so the caller's variable cannot be changed from inside here.
        score += amount;
    }
};

// ---------- Required free functions ----------

// 1) Pass by reference
void addMove(Player& who, int step) {
    if (step != 1 && step != 2 && step != 3) {
        std::cout << "Invalid step (use 1, 2, or 3). No change.\n";
        return;
    }
    // 'who' is a reference, so changes here affect the original Player object.
    who.addToScore(step);
    std::cout << who.getName() << " now has " << who.getScore() << ".\n";
}

// 2) Pointer to primitive
void useBonus(int* bonusPtr, Player& who) {
    // *bonusPtr means "the int value stored at the address bonusPtr points to".
    if (bonusPtr == nullptr) return;

    if (*bonusPtr <= 0) {
        std::cout << "Bonus not available.\n";
        return;
    }

    who.addToScore(*bonusPtr);
    std::cout << who.getName() << " used +" << *bonusPtr
              << " bonus. Score is now " << who.getScore() << ".\n";
    *bonusPtr = 0; // one-time use only
}

// 3) Deterministic computer helper: returns 1 or 2 in a fixed pattern
int compStep() {
    static int turn = 0;      // static local (persists across calls, not a global)
    return (turn++ % 2) + 1;  // 1,2,1,2,1,2,...
}

int main() {
    const int TARGET = 20;

    // Players on the stack
    Player you("You", 0);
    Player computer("Computer", 0);

    // One-time bonus (+2)
    int bonus = 2;

    std::cout << "=== Race to 20 ===\n";
    std::cout << "Add 1, 2, or 3 on your turn. You also have a one-time +2 bonus.\n";

    bool quit = false;
    while (!quit) {
        std::cout << "\nYour score: " << you.getScore()
                  << " | Computer: " << computer.getScore() << "\n";
        std::cout << "Menu:\n"
                     " 1) Add 1\n"
                     " 2) Add 2\n"
                     " 3) Add 3\n"
                     " 4) Use one-time bonus (+2)\n"
                     " 5) Quit\n"
                     "Choice: ";

        int choice;
        if (!(std::cin >> choice)) {
            // Input rule: no crashing on letters / non-numeric input
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a number 1-5.\n";
            continue;
        }

        if (choice == 5) {
            quit = true;
            break;
        }

        // Handle human move without reading inside helpers
        if (choice >= 1 && choice <= 3) {
            addMove(you, choice);
        } else if (choice == 4) {
            useBonus(&bonus, you);
        } else {
            std::cout << "Please choose 1-5.\n";
            continue;
        }

        // End condition: if human reaches/passes 20, stop immediately
        if (you.hasWon(TARGET)) {
            std::cout << "\nFinal scores: You: " << you.getScore()
                      << " | Computer: " << computer.getScore() << "\n";
            if (computer.hasWon(TARGET)) {
                std::cout << "Result: tie.\n";
            } else {
                std::cout << "Result: you win!\n";
            }
            break;
        }

        // Computer move (deterministic 1 or 2)
        int step = compStep();
        addMove(computer, step);

        // Check end after computer move
        if (computer.hasWon(TARGET)) {
            std::cout << "\nFinal scores — You: " << you.getScore()
                      << " | Computer: " << computer.getScore() << "\n";
            if (you.hasWon(TARGET)) {
                std::cout << "Result: tie.\n";
            } else {
                std::cout << "Result: computer wins.\n";
            }
            break;
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
