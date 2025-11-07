//
// final_driver.cpp
// Main driver to select and play different games
// 
//  TO COMPILE : 
// g++ final_driver.cpp \
// tictactoe/tictactoe.cpp \
// handcricket/handcricket.cpp \
// minesweeper/minesweeper.cpp \
// battleship/Battleship.cpp \
// connect4/connectfour.cpp \
// wordle/wordle.cpp \
// rockpaperscissors/rps.cpp \
// -o arcade.exe -std=c++17 -Wall
// 




#include <iostream>
#include <vector>
#include <memory>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <conio.h>  // Windows getch()
#define CLEAR "cls"


#include "Game.h"
#include "tictactoe/tictactoe.h"
#include "handcricket/handcricket.h"
#include "minesweeper/minesweeper.h"
#include "battleship/Battleship.h"
#include "connect4/connectfour.h"
#include "wordle/wordle.h"
#include "rockpaperscissors/rps.h"
// #include "game2048.h"
// #include "dotandboxes.h"

using namespace std;

void showAnimatedTitle() {
    system(CLEAR);
    string title = "🕹️  MINI - GAMES  ARCADE  🎯";
    for (char c : title) {
        cout << c << flush;
        this_thread::sleep_for(chrono::milliseconds(60));
    }
    cout << "\n\n";
    this_thread::sleep_for(chrono::milliseconds(400));
}

void clearScreen() {
    system(CLEAR);
}

int main() {
    vector<unique_ptr<Game>> games;
    games.push_back(make_unique<Tictactoe>());
    games.push_back(make_unique<Minesweeper>());
    games.push_back(make_unique<Battleship>());
    games.push_back(make_unique<Wordle>());

    showAnimatedTitle();

    cout << "Select a game by pressing its number key:\n\n";
    for (size_t i = 0; i < games.size(); ++i)
        cout << "[" << (i + 1) << "] " << games[i]->getName() << "\n";
    cout << "\n[0] Exit\n";

    cout << "\nYour choice: ";

    char ch = getch(); // instant keypress
    int choice = ch - '0';

    if (choice == 0 || choice > (int)games.size()) {
        clearScreen();
        cout << "Goodbye!\n";
        return 0;
    }

    clearScreen();
    cout << "Starting " << games[choice - 1]->getName() << "...\n";
    this_thread::sleep_for(chrono::milliseconds(600));
    clearScreen();

    games[choice - 1]->showRules();
    games[choice - 1]->start();

    cout << "\nThanks for playing " << games[choice - 1]->getName() << "!\n";
    return 0;
}
