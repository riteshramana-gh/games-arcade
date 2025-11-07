// LOHITH KUMAR
// CS24B1015
// Tic Tac Toe - Demonstrates Encapsulation, Abstraction, Inheritance,
// Polymorphism, and Operator Overloading (up to Deadline 2)

#include "first.h"
#include "first.cpp"
#include <iostream>
using namespace std;

// Utility function to clear the console screen
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main() {
    cout << "===== TIC TAC TOE =====\n";
    cout << "1. Player vs Player\n";
    cout << "2. Player vs Computer\n";
    cout << "3. Computer vs Computer\n";
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;

    Board board;
    Player* p0 = nullptr;
    Player* p1 = nullptr;

    switch (choice) {
        case 1:
            p0 = new HumanPlayer(0);
            p1 = new HumanPlayer(1);
            break;
        case 2:
            p0 = new HumanPlayer(0);
            p1 = new ComputerPlayer(1);
            break;
        case 3:
            p0 = new ComputerPlayer(0);
            p1 = new ComputerPlayer(1);
            break;
        default:
            cout << "Invalid option.\n";
            return 0;
    }

    clearScreen();
    cout << board;

    while (true) {
        Player* cur = (board.getCurrentPlayer() == p0->getId()) ? p0 : p1;
        pair<int, int> move = cur->getMove();
        int r = move.first;
        int c = move.second;

        if (!board.makeMove(r, c)) {
            cout << "Invalid move! Try again.\n";
            continue;
        }

        clearScreen();
        cout << board;

        if (board.checkWin()) {
            cout << "Player " << board.getCurrentPlayer() << " wins!\n";
            break;
        }

        if (board.checkDraw()) {
            cout << "It's a draw!\n";
            break;
        }

        board.switchPlayer();
    }

    delete p0;
    delete p1;

    return 0;
}
