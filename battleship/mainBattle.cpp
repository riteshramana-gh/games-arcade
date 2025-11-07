#include "Battleship.h"
#include "connectfour.h"
#include "Leaderboard.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <limits>
#include <string>
using namespace std;

// --- Color Codes ---
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define ORANGE "\033[38;2;255;165;0m"

// --- Clear Screen Helper ---
#ifdef _WIN32
    #define CLEAR_COMMAND "cls"
#else
    #define CLEAR_COMMAND "clear"
#endif

void clearScreen() {
    system(CLEAR_COMMAND);
}

// --- Animated Intro ---
void animatedIntro() {
    clearScreen();

    string lines[] = {
        "",
       "               ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::",
       "               ::########::'####:'##::::'##:'########:'##:::::::'########::'#######::'########:::'######:::'########:",
       "               ::##.... ##:. ##::. ##::'##:: ##.....:: ##::::::: ##.....::'##.... ##: ##.... ##:'##... ##:: ##.....::",
       "               ::##:::: ##:: ##:::. ##'##::: ##::::::: ##::::::: ##::::::: ##:::: ##: ##:::: ##: ##:::..::: ##:::::::",
       "               ::########::: ##::::. ###:::: ######::: ##::::::: ######::: ##:::: ##: ########:: ##::'####: ######:::",
       "               ::##.....:::: ##:::: ## ##::: ##...:::: ##::::::: ##...:::: ##:::: ##: ##.. ##::: ##::: ##:: ##...::::",
       "               ::##::::::::: ##::: ##:. ##:: ##::::::: ##::::::: ##::::::: ##:::: ##: ##::. ##:: ##::: ##:: ##:::::::",
       "               ::##::::::::'####: ##:::. ##: ########: ########: ##:::::::. #######:: ##:::. ##:. ######::: ########:",
       "               ::..:::::::::....::..:::::..::........::........::..:::::::::.......:::..:::::..:::......::::........:"
    };
    for (int i = 0; i < 10; i++) {
        cout << RED << lines[i] << RESET << endl;
        this_thread::sleep_for(chrono::milliseconds(150));
    }

    cout << YELLOW << "\n                                                    ⚔️  MULTI-GAME ENGINE  ⚔️\n" << RESET;
    cout << "\n                                                  Press Enter to continue...";
    cin.get();
}

// --- Game Intro ---
void gameIntro(const string logo[], int size) {
    clearScreen();

    for (int i = 0; i < size; i++) {
        cout <<GREEN << logo[i] << RESET << endl;
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}


// --- Main Menu ---
void mainMenu() {
    int choice;
    animatedIntro();

    while (true) {
        clearScreen();
        string lines[] = {
            "     ██████   ██████            ███                ██████   ██████                               ",
            "    ░░██████ ██████            ░░░                ░░██████ ██████                                ",
            "     ░███░█████░███   ██████   ████  ████████      ░███░█████░███   ██████  ████████   █████ ████",
            "     ░███░░███ ░███  ░░░░░███ ░░███ ░░███░░███     ░███░░███ ░███  ███░░███░░███░░███ ░░███ ░███ ",
            "     ░███ ░░░  ░███   ███████  ░███  ░███ ░███     ░███ ░░░  ░███ ░███████  ░███ ░███  ░███ ░███ ",
            "     ░███      ░███  ███░░███  ░███  ░███ ░███     ░███      ░███ ░███░░░   ░███ ░███  ░███ ░███ ",
            "     █████     █████░░████████ █████ ████ █████    █████     █████░░██████  ████ █████ ░░████████",
            "    ░░░░░     ░░░░░  ░░░░░░░░ ░░░░░ ░░░░ ░░░░░    ░░░░░     ░░░░░  ░░░░░░  ░░░░ ░░░░░   ░░░░░░░░ \n"
        };
        for (int i = 0; i < 8; i++) {
            cout << ORANGE << lines[i] << RESET << endl;
            this_thread::sleep_for(chrono::milliseconds(150));
        }

        cout << RED << "     ════════════════════════════════════ " << endl;
        cout << RED << "      ║" << CYAN << "1. Play Battleship" << RED << "              ║" << endl;
        cout << RED << "      ║" << CYAN << "2. Play Connectfour" << RED << "             ║" << endl;
        cout << RED << "      ║" << YELLOW << "3. View Leaderboard" << RED << "             ║" << endl;
        cout << RED << "      ║" << GREEN << "4. Exit" << RESET << RED << "                         ║" << endl;
        cout << RED << "     ════════════════════════════════════" << endl;
        cout << "\nEnter choice: " << RESET;

        if (!(cin >> choice)) {
            cout << RED << "Invalid input. Please enter a number (1-3).\n" << RESET;
            cin.clear();
            this_thread::sleep_for(chrono::seconds(2));
            continue;
        }

        if (choice == 1) {
            clearScreen();

            string logo[] = {
                "██████╗  █████╗ ████████╗████████╗██╗     ███████╗███████╗██╗  ██╗██╗██████╗",
                "██╔══██╗██╔══██╗╚══██╔══╝╚══██╔══╝██║     ██╔════╝██╔════╝██║  ██║██║██╔══██╗",
                "██████╔╝███████║   ██║      ██║   ██║     █████╗  ███████╗███████║██║██║  ██║",
                "██╔══██╗██╔══██║   ██║      ██║   ██║     ██╔══╝  ╚════██║██╔══██║██║██████║",
                "██║  ██║██║  ██║   ██║      ██║   ███████╗███████╗███████║██║  ██║██║██╔╝",
                "██████╗╝╚═╝  ╚═╝   ╚═╝      ╚═╝   ╚══════╝╚══════╝╚══════╝╚═╝  ╚═╝╚═╝██╝ ",
                "╚═════╝                                                              ╚═╝ "
            };
            gameIntro(logo, 7);

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string playerName;
            cout << CYAN << "\nEnter your name: " << RESET;
            getline(cin, playerName);

            // --- Polymorphism in action ---
            Game* game = new Battleship(playerName);  // pass name to Game base
            game->start();  // virtual call resolved to Battleship::start()
            delete game;    // cleanup

            cout << "\nReturning to main menu in 3 seconds...\n";
            this_thread::sleep_for(chrono::seconds(3));
        }
        else if (choice == 2) {
            clearScreen();

            string logo[] = {
             "   _______  _______  _        _        _______  _______ _________ ___   ",
             "  (  ____ \\(  ___  )( (    /|( (    /|(  ____ \\(  ____  \\__   __//   )  ",
             "  | (    \\/| (   ) ||  \\  ( ||  \\  ( || (    \\/| (    \\/   ) (  / /) |  ",
             "  | |      | |   | ||   \\ | ||   \\ | || (__    | |         | | / (_) (_ ",
             "  | |      | |   | || (\\ \\) || (\\ \\) ||  __)   | |         | |(____   _)",
             "  | |      | |   | || | \\   || | \\   || (      | |         | |     ) (  ",
             "  | (____/\\| (___) || )  \\  || )  \\  || (____/\\| (____/\\   | |     | |  ",
             "  (_______/(_______)|/    )_)|/    )_)(_______/(_______/   )_(     (_)  "
            };
            gameIntro(logo, 8);

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string playerName;
            cout << CYAN << "\nEnter your name: " << RESET;
            getline(cin, playerName);

            Game* game = new Connect4(playerName);
            game->start();
            delete game;

            cout << "\nReturning to main menu in 3 seconds...\n";
            this_thread::sleep_for(chrono::seconds(3));
        }
        else if (choice == 3) {
            clearScreen();
            cout << YELLOW << "🏆 COMBINED LEADERBOARD 🏆" << RESET << endl;

            Leaderboard battleshipLB("Battleship");
            Leaderboard connect4LB("Connect4");

            // Combine both using overloaded operator+
            Leaderboard combinedLB = battleshipLB + connect4LB;

            cout << combinedLB;  // print the merged leaderboard

            cout << "\nPress Enter to return to menu...";
            cin.ignore();
            cin.get();
        }

        else if (choice == 4) {
            clearScreen();
            cout << GREEN << "👋 Thanks for playing!" << RESET << endl;
            break;
        }
        else {
            cout << RED << "Invalid choice. Try again.\n" << RESET;
            this_thread::sleep_for(chrono::seconds(2));
        }
    }
}

int main() {
    mainMenu();
    return 0;
}
