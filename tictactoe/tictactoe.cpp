
// LOHITH KUMAR - CS24B1015


#include <iostream>
#include <cstdlib>
#include <ctime>
#include "tictactoe.h"
using namespace std;




// ===== Tictactoe methods =====
ttt::Tictactoe::Tictactoe() {
    for (int i=0; i<3; i++)
        for (int j=0; j<3; j++)
            a[i][j] = -1;
    currentp = 0;
    srand(time(0));
}

void ttt::Tictactoe::display() const {
    cout << "\n";
    for (int i=0; i<3; i++) {
        cout << " ";
        for (int j=0; j<3; j++) {
            if (a[i][j] == -1) cout << ".";
            else cout << a[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "___|___|___\n";
    }
    cout << "\n";
}

bool ttt::Tictactoe::makeMove(int r, int c) {
    if (r < 0 || r > 2 || c < 0 || c > 2) return false;
    if (a[r][c] != -1) return false;
    a[r][c] = currentp;
    return true;
}

bool ttt::Tictactoe::checkWin() const {
    int p = currentp;
    for (int i=0; i<3; i++)
        if (a[i][0]==p && a[i][1]==p && a[i][2]==p) return true;
    for (int i=0; i<3; i++)
        if (a[0][i]==p && a[1][i]==p && a[2][i]==p) return true;
    if (a[0][0]==p && a[1][1]==p && a[2][2]==p) return true;
    if (a[0][2]==p && a[1][1]==p && a[2][0]==p) return true;
    return false;
}

bool ttt::Tictactoe::checkDraw() const {
    for (int i=0; i<3; i++)
        for (int j=0; j<3; j++)
            if (a[i][j]==-1) return false;
    return true;
}

void ttt::Tictactoe::switchPlayer() {
    currentp = (currentp==0)?1:0;
}

void ttt::Tictactoe::menu(){
    cout << "===== TIC TAC TOE =====\n";
    cout << "1. Player vs Player\n";
    cout << "2. Player vs Computer\n";
    cout << "3. Computer vs Computer\n";
    cout << "Enter your choice: ";
}

void ttt::Tictactoe::start(){

    int choice;
    cin >> choice;

    ttt::Tictactoe board;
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
    }

    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif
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

    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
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
}

void ttt::Tictactoe::showLogo() {
    string logo[] = {
"  _______ _        _______             _______          ",
" |__   __(_)      |__   __|           |__   __|         ",
"    | |   _  ___     | | __ _  ___ ___  | | ___   ___   ",
"    | |  | |/ _ \\    | |/ _` |/ __/ _ \\ | |/ _ \\ / _ \\  ",
"    | |  | |  __/    | | (_| | (_|  __/ | | (_) |  __/  ",
"    |_|  |_|\\___|    |_|\\__,_|\\___\\___| |_|\\___/ \\___|  ",
"                                                        ",
"                     T I C   T A C   T O E              "
};
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    for (int i = 0; i < 7; i++)
    {
        cout << "\033[35m"<< logo[i] << RESET << endl;
        sleep_for_ms(100);
    }
}


void ttt::Tictactoe::showRules() {
    std::cout << "Tic Tac Toe Rules:\n";
    cout << "1. The game is played on a 3x3 grid.\n";
    cout << "2. Player 0 uses '0' and Player 1 uses '1'.\n";
    cout << "3. Players take turns placing their marks in empty cells.\n";
    cout << "4. The first player to get 3 of their marks in a row (horizontally, vertically, or diagonally) wins.\n";
    cout << "5. If all cells are filled and no player has 3 in a row, the game is a draw.\n";
}

void ttt::Tictactoe::reset(){
    for (int i=0; i<3; i++)
        for (int j=0; j<3; j++)
            a[i][j] = -1;
    currentp = 0;
}


namespace ttt {
// ===== Operator Overloading =====
ostream& operator<<(ostream& os, const Tictactoe& b) {
    os << "\n";
    for (int i=0; i<3; i++) {
        os << " ";
        for (int j=0; j<3; j++) {
            if (b.a[i][j] == -1) os << ".";
            else os << b.a[i][j];
            if (j < 2) os << " | ";
        }
        os << "\n";
        if (i < 2) os << "___|___|___\n";
    }
    os << "\n";
    return os;
}
}
// ===== Player methods =====
pair<int,int> ttt::HumanPlayer::getMove() {
    int r, c;
    cout << "Enter your move (row col): ";
    cin >> r >> c;
    return {r, c};
}

pair<int,int> ttt::ComputerPlayer::getMove() {
    int r, c;
    do {
        r = rand() % 3;
        c = rand() % 3;
    } while (r < 0 || r > 2 || c < 0 || c > 2);
    cout << "Computer chooses (" << r << ", " << c << ")\n";
    return {r, c};
}

