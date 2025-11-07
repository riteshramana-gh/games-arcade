
#include "../neededheaders.h"



using namespace std;

class Cell {
    bool mine;
    
    bool revealed;
    
    bool flagged;
    
    int adjacentMines;

public:
    Cell() : mine(false), revealed(false), flagged(false), adjacentMines(0) {}

    void setMine();
    
    bool isMine() const;
    
    bool isRevealed() const;
    
    bool isFlagged() const;

    void toggleFlag();
    
    void reveal() ;

    void setAdjacent(int n);
    
    int getAdjacent() const;

    char displayChar(bool revealAll) const ;
};

class Minesweeper: public Game {
    int rows, cols, mines;

    vector<vector<Cell>> grid;
    
    int cursorX, cursorY;
    
    bool gameOver;
    
    bool win;

public:
    Minesweeper(int r, int c, int m)
        : rows(r), cols(c), mines(m), cursorX(0), cursorY(0),
          gameOver(false), win(false), grid(r, vector<Cell>(c)) {
        placeMines();
        calculateAdjacency();
    }

    void placeMines();

    void calculateAdjacency();

    void display(bool revealAll) ;

    void move(char dir) ;

    void revealCell();

    void floodReveal(int x, int y);

    void toggleFlag();
    
    void checkWin() ;

    void play() ;
    
    void display() const override {
        const_cast<Minesweeper*>(this)->display(false);
    }

    void showLogo() override;
    
    void start() override;

    void showRules() override;
    
    void reset() override;

    string getName() const override { return "Minesweeper"; }

};