//
// final_driver.cpp
// Main driver to select and play different games
// 
//  TO COMPILE : linux 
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
// WINDOWS :
// g++ `
// final_driver.cpp `
// tictactoe/tictactoe.cpp `
// handcricket/handcricket.cpp `
// minesweeper/minesweeper.cpp `
// battleship/Battleship.cpp `
// connect4/connectfour.cpp `
// wordle/wordle.cpp `
// rockpaperscissors/rps.cpp `
// -o arcade.exe -std=c++17 -Wall




#include <iostream>
#include <vector>
#include <memory>
#include <thread>

#include <chrono>
#include <cstdlib>
#include <conio.h>  // Windows getch()

#ifdef _WIN32
#include <windows.h>
#define CLEAR_CMD "cls"
#else
#include <unistd.h>
#define CLEAR_CMD "clear"
#endif

inline void clearScreen() {
    system(CLEAR_CMD);
}

#ifdef _WIN32
#include <windows.h>
#define sleep_for_ms(x) Sleep(x)
#else
#include <unistd.h>
#define sleep_for_ms(x) usleep((x) * 1000)
#endif


#include "Game.h"
#include "tictactoe/tictactoe.h"
#include "handcricket/handcricket.h"
#include "minesweeper/minesweeper.h"
#include "battleship/Battleship.h"
#include "battleship/connectfour.h"
#include "wordle/wordle.h"
#include "rockpaperscissors/rps.h"
// #include "game2048.h"
// #include "dotandboxes.h"

using namespace std;

void showAnimatedTitle() {
    string title[] = {
        "     █████╗ ██████╗  ██████╗ █████╗ ██████╗ ███████╗",
        "    ██╔══██╗██╔══██╗██╔════╝██╔══██╗██╔══██╗██╔════╝",
        "    ███████║██████╔╝██║     ███████║██║  ██║█████╗  ",
        "    ██╔══██║██╔══██╗██║     ██╔══██║██║  ██║██╔══╝  ",
        "    ██║  ██║██║  ██║╚██████╗██║  ██║██████╔╝███████╗",
        "    ╚═╝  ╚═╝╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝╚═════╝ ╚══════╝",
        "                                                     ",
        "             ★ WELCOME TO THE ARCADE ★               "
    };

    clearScreen();

    for (const auto& line : title) {
        cout << line << endl;
        sleep_for_ms(200); // platform-safe sleep
    }

    sleep_for_ms(500);
    clearScreen();
}


int main() {
    vector<unique_ptr<Game>> games;
    games.push_back(make_unique<ttt::Tictactoe>());//correct
    games.push_back(make_unique<handcricket::HandCricket>()); //correct
    games.push_back(make_unique<Minesweeper>(9,9,10)); //correct
    games.push_back(make_unique<Battleship>("Player")); //correct
    games.push_back(make_unique<Connect4>()); //correct
    games.push_back(make_unique<Wordle>()); // correct
    games.push_back(make_unique<rps>());//correct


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
    sleep_for_ms(600);
    clearScreen();

    games[choice - 1]->showLogo();
    games[choice - 1]->showRules();
    games[choice - 1]->start();

    cout << "\nThanks for playing " << games[choice - 1]->getName() << "!\n";
    return 0;
}
