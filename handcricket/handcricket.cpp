// second.cpp
// LOHITH KUMAR - CS24B1015
#include "handcricket.h"

namespace handcricket{
// ===== Operator Overloading =====
ostream& operator<<(ostream& os, const Player& p) {
    os << p.name << " scored " << p.score << " runs.";
    return os;
}
}

// ===== Player Methods =====
int handcricket::HumanPlayer::getMove() {
    int n;
    cout << this->name << ", enter your number (1-6): ";
    cin >> n;
    while (n < 1 || n > 6) {
        cout << "Invalid! Enter a number between 1 and 6: ";
        cin >> n;
    }
    return n;
}

int handcricket::ComputerPlayer::getMove() {
    int n = (rand() % 6) + 1;
    cout << this->name << " chose: " << n << "\n";
    return n;
}

// ===== HandCricket Methods =====
handcricket::HandCricket::HandCricket(Player* p1, Player* p2) {
    this->player1 = p1;
    this->player2 = p2;
    srand(time(0));
}
void handcricket::HandCricket::playInnings(Player* batsman, Player* bowler) {
    batsman->resetScore();
    cout << "\n" << batsman->getName() << " is batting!\n";
    for (int ball = 1; ball <= this->MAX_BALLS; ++ball) {
        cout << "Ball " << ball << " -> ";
        int bat = batsman->getMove();
        int bowl = bowler->getMove();

        if (bat == bowl) {
            cout << "OUT!\n";
            break;
        } else {
            batsman->addScore(bat);
            cout << batsman->getName() << " scores " << bat 
                 << " runs! Total: " << batsman->getScore() << "\n";
        }
    }
    cout << batsman->getName() << "'s innings over. Final score: " 
         << batsman->getScore() << "\n";
}

void handcricket::HandCricket::play() {
    cout << "HAND CRICKET: SUPER OVER\n";

    // First innings
    this->playInnings(this->player1, this->player2);

    cout << "\n--- Now it's " << this->player2->getName() << "'s turn to bat ---\n";
    this->playInnings(this->player2, this->player1);

    cout << "\nMATCH RESULT\n";
    cout << *(this->player1) << "\n";
    cout << *(this->player2) << "\n";

    if (this->player1->getScore() > this->player2->getScore())
        cout << this->player1->getName() << " wins\n";
    else if (this->player2->getScore() > this->player1->getScore())
        cout << this->player2->getName() << " wins\n";
    else
        cout << "It's a draw!\n";
}

void handcricket::HandCricket::showLogo() {
    string logo[] = {
"  _    _                 _     _____      _      _        _    ",
" | |  | |               | |   / ____|    (_)    | |      | |   ",
" | |__| | __ _ _ __   __| |  | |     _ __ _  ___| | _____| |_  ",
" |  __  |/ _` | '_ \\ / _` |  | |    | '__| |/ __| |/ / _ \\ __| ",
" | |  | | (_| | | | | (_| |  | |____| |  | | (__|   <  __/ |_  ",
" |_|  |_|\\__,_|_| |_|\\__,_|   \\_____|_|  |_|\\___|_|\\_\\___|\\__| ",
"                                                                ",
"                      H A N D   C R I C K E T                   "};
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    for (const string& line : logo) {
        cout << GREEN << line << RESET << endl;
        sleep_for_ms(100);

};

}

void handcricket::HandCricket::display() const {
}
void handcricket::HandCricket::start(){
    srand(time(0));
    this->showRules();
    HumanPlayer p1("You");
    ComputerPlayer p2("Computer");
    player1 = &p1;
    player2 = &p2;

    this->play();

}

void handcricket::HandCricket::showRules() {
    cout << "=== HAND CRICKET RULES ===\n";
    cout << "1. Each player gets to bat for a maximum of " 
         << this->MAX_BALLS << " balls.\n";
    cout << "2. Players choose a number between 1 and 6 each ball.\n";
    cout << "3. If both players choose the same number, the batsman is OUT.\n";
    cout << "4. The batsman's score is the sum of all runs scored before getting out or completing the overs.\n";
    cout << "5. The player with the higher score at the end wins!\n";
    cout << "==========================\n";
}

void handcricket::HandCricket::reset() {
    this->player1->resetScore();
    this->player2->resetScore();
}
