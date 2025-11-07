// second.h
// LOHITH KUMAR - CS24B1015
// Hand Cricket Super Over Game
// Demonstrates: Encapsulation, Abstraction, Inheritance, Polymorphism, Operator Overloading

#ifndef SECOND_H
#define SECOND_H

#include "../neededheaders.h"

namespace HandCricket{
    // ===== Abstraction =====
    class Player {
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
        friend ostream& operator<<(ostream& os, const Player& p);
    };
}


// ===== Inheritance =====
class HumanPlayer : public HandCricket::Player {
public:
    HumanPlayer(string n) : HandCricket::Player(n) {}
    int getMove() override;
};

class ComputerPlayer : public HandCricket::Player {
public:
    ComputerPlayer(string n) : HandCricket::Player(n) {}
    int getMove() override;
};

// ===== Encapsulation =====
class HandCricket : public Game {
private:
    HandCricket::Player* player1;
    HandCricket::Player* player2;
    const int MAX_BALLS = 6;

public:
    HandCricket(HandCricket::Player* p1, HandCricket::Player* p2);
    void playInnings(HandCricket::Player* batsman, HandCricket::Player* bowler);
    void play();
    void start() override;
    ~HandCricket(){}
    void showRules() override;
    void reset() override;
    string getName() const override { return "Hand Cricket"; }
};

#endif
