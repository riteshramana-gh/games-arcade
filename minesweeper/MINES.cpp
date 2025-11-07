#include "minesweeper.cpp"

int main() {
    int rows = 10, cols = 10, mines = 10;
    Board board(rows, cols, mines);
    board.play();
    return 0;
}