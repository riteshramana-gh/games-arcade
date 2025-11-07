
#include "../neededheaders.h"


using namespace std;

class rps: public Game
{
private:
    int userChoice;
    int computerChoice;

    string getChoiceName(int choice);

public:
    rps();
    void displayMenu();
    void getUserChoice();
    void generateComputerChoice();
    void displayChoices();
    void determineWinner();

    void showLogo() override;
    void display() const override;
    void start() override;
    void showRules() override;
    void reset() override;

    string getName() const override { return "Rock Paper Scissors"; }
};
