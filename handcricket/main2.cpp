// main2.cpp
// LOHITH KUMAR - CS24B1015
#include "second.cpp"
using namespace std;

int main() {
    
    srand(time(0));
    HumanPlayer p1("You");
    ComputerPlayer p2("Computer");

    Game match(&p1, &p2);
    match.start();

    return 0;
}
