// second.h
// LOHITH KUMAR - CS24B1015
// Hand Cricket Super Over Game
// Demonstrates: Encapsulation, Abstraction, Inheritance, Polymorphism, Operator Overloading

#ifndef SECOND_H
#define SECOND_H

#include "../neededheaders.h"

namespace handcricket
{
    // ===== Abstraction =====
    class Player
    {
    protected:
        string name;
        int score;

    public:
        Player(string n) : name(n), score(0) {}
        virtual ~Player() = default;

        virtual int getMove() = 0; // pure virtual → abstraction
        void addScore(int runs) { this->score += runs; }
        void resetScore() { this->score = 0; }
        int getScore() const { return this->score; }
        string getName() const { return this->name; }

        // ===== Operator Overloading =====
        friend ostream &operator<<(ostream &os, const Player &p);
    };
    // ===== Inheritance =====
    class HumanPlayer : public Player
    {
    public:
        HumanPlayer(string n) : Player(n) {}
        int getMove() override;
    };

    class ComputerPlayer : public Player
    {
    public:
        ComputerPlayer(string n) : Player(n) {}
        int getMove() override;
    };

    // ===== Encapsulation =====
    class HandCricket : public Game
    {
    private:
        Player *player1;
        Player *player2;
        const int MAX_BALLS = 6;

    public:
        HandCricket(Player *p1, Player *p2);
        HandCricket(){}
        void playInnings(Player *batsman, Player *bowler);
        void play();

        void showLogo() override;
        void display() const override;
        void start() override;
        ~HandCricket() {}
        void showRules() override;
        void reset() override;
        string getName() const override { return "Hand Cricket"; }
    };
}
#endif
