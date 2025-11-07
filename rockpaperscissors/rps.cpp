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