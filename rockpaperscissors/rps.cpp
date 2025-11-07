#include "rps.h"

rps::rps()
{
    srand(time(NULL));
    userChoice = 0;
    computerChoice = 0;
}

void rps::displayMenu()
{
    cout << "===== Stone Paper Scissor rps =====" << endl;
    cout << "1) Rock" << endl;
    cout << "2) Paper" << endl;
    cout << "3) Scissor" << endl;
}

void rps::getUserChoice()
{
    cout << "Enter your choice (1-3): ";
    cin >> userChoice;

    while (userChoice < 1 || userChoice > 3)
    {
        cout << "Invalid choice! Please enter 1, 2, or 3: ";
        cin >> userChoice;
    }
}

void rps::generateComputerChoice()
{
    computerChoice = rand() % 3 + 1;
}

string rps::getChoiceName(int choice)
{
    switch (choice)
    {
    case 1:
        return "Rock";
    case 2:
        return "Paper";
    case 3:
        return "Scissor";
    default:
        return "Unknown";
    }
}

void rps::displayChoices()
{
    cout << "You chose: " << getChoiceName(userChoice) << endl;
    cout << "Computer chose: " << getChoiceName(computerChoice) << endl;
}

void rps::determineWinner()
{
    if (userChoice == computerChoice)
    {
        cout << "Result: It's a tie!" << endl;
    }
    else if ((userChoice == 1 && computerChoice == 3) ||
             (userChoice == 2 && computerChoice == 1) ||
             (userChoice == 3 && computerChoice == 2))
    {
        cout << "Result: You win!" << endl;
    }
    else
    {
        cout << "Result: You lose!" << endl;
    }
}

void rps::showLogo()
{
    string logo[] = {
        " _____            _           _____                          _____ _                     ",
        "|  __ \\          | |         |  __ \\                        / ____| |                    ",
        "| |__) |___   ___| | __ _ ___| |__) |__  _ __ ___  ___ _ __| (___ | |__   ___  ___ _ __  ",
        "|  _  // _ \\ / __| |/ _` / __|  ___/ _ \\| '__/ _ \\/ _ \\ '__|\\___ \\| '_ \\ / _ \\/ _ \\ '_ \\ ",
        "| | \\ \\ (_) | (__| | (_| \\__ \\ |  | (_) | | |  __/  __/ |   ____) | | | |  __/  __/ |_) |",
        "|_|  \\_\\___/ \\___|_|\\__,_|___/_|   \\___/|_|  \\___|\\___|_|  |_____/|_| |_|\\___|\\___| .__/ ",
        "                                                                                   | |    ",
        "                                                                                   |_|    ",
        "                                R O C K   P A P E R   S C I S S O R S                     "};
    #if _WIN32
        system("cls");
    #else
        system("clear");
    #endif

    #define CYAN "\033[36m"
    #define RESET "\033[0m"

    for (const auto &line : logo)
    {
        cout << CYAN << line << RESET << '\n';
        sleep_for_ms(100);
    }
    cout << "\n";
    sleep_for_ms(100);
}

void rps::start()
{
    displayMenu();
    getUserChoice();
    generateComputerChoice();
    displayChoices();
    determineWinner();
}
void rps::showRules()
{
    cout << "Rules of Rock Paper Scissors:" << endl;
    cout << "1) Rock crushes Scissors" << endl;
    cout << "2) Scissors cuts Paper" << endl;
    cout << "3) Paper covers Rock" << endl;
}
void rps::reset()
{
    userChoice = 0;
    computerChoice = 0;
}

void rps::display() const
{
    cout << "===== Rock Paper Scissors Game =====" << endl;
}