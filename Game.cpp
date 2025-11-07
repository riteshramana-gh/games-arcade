#include "Game.h"

Game::Game(string gName, string pName, int s)
    : gameName(gName), player(pName, gName, s) {}  // use Player composition

Game::~Game() {}

ostream& operator<<(ostream& out, const Game& g) {
    g.display();  // polymorphic call
    return out;
}
