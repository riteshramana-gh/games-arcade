#ifndef BATTLESHIP_H
#define BATTLESHIP_H

#include "../neededheaders.h"

class Battleship : public Game {
private:
    // --- Game Boards ---
    std::string playerGrid[5][5]; // Player's own board
    std::string aiGrid[5][5];     // AI's actual ships
    std::string aiView[5][5];     // What player sees of AI board
    bool playerShips[5][5];
    bool aiShips[5][5];
    int size;

    struct Coord { int r, c; };

    std::vector<int> shipSizes = {2, 3, 3, 4};
    std::vector<Coord> aiHits;

    // --- Helper Functions ---
    bool canPlaceShip(bool gridShips[][5], int r, int c, int len, bool horizontal) const;
    void placeShipOn(bool gridShips[][5], std::string grid[][5], int r, int c, int len, bool horizontal);
    void placeAIShips();
    void placePlayerShips();
    void drawBoardsSideBySide() const;
    bool allAIShipsSunk() const;
    bool allPlayerShipsSunk() const;
    void aiTurn();

public:
    // --- Constructor ---
    Battleship(std::string playerName = "Player");

    // --- Core Gameplay Functions ---
    void showLogo() override;
    void showRules() override;
    void start() override;
    void reset() override;

    // --- Board Display Override (called by cout << *this) ---
    void display() const override;  // just calls drawBoardsSideBySide()
    string getName() const override { return "Battleship"; }
};

#endif // BATTLESHIP_H
