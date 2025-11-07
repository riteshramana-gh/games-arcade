// LOHITH KUMAR - CS24B1015

#ifndef TICTACTOE_H
#define TICTACTOE_H

#include "../neededheaders.h"

// ===== Abstraction =====
// Abstract base class for all players
namespace ttt
{
    class Player
    {
    protected:
        int id; // 0 or 1
    public:
        Player(int pid) : id(pid) {}
        virtual ~Player() = default;

        int getId() const { return id; }

        // pure virtual → abstraction + polymorphism
        virtual std::pair<int, int> getMove() = 0;
    };

    // ===== Inheritance & Polymorphism =====
    // Human player: derived class

    class HumanPlayer : public Player
    {
    public:
        HumanPlayer(int pid) : Player(pid) {}
        std::pair<int, int> getMove() override;
    };

    // Simple computer player: derived class
    class ComputerPlayer : public Player
    {
    public:
        ComputerPlayer(int pid) : Player(pid) {}
        std::pair<int, int> getMove() override;
    };

    // ===== Encapsulation =====
    class Tictactoe : public Game
    {
    private:
        int a[3][3];  // game board
        int currentp; // current player
    public:
        Tictactoe(); // constructor

        bool makeMove(int, int);
        bool checkWin() const;
        bool checkDraw() const;
        void switchPlayer();
        int getCurrentPlayer() const { return currentp; }
        void menu();

        // ===== Operator Overloading =====
        friend std::ostream &operator<<(std::ostream &os, const Tictactoe &b);

        void display() const override;
        void showLogo() override;
        void start() override;
        void showRules() override;
        void reset() override;

        string getName() const override { return "Tic Tac Toe"; }
    };
}
#endif
