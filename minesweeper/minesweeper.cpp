#include "minesweeper.h"

void Cell::setMine() { mine = true; }
bool Cell::isMine() const { return mine; }
bool Cell::isRevealed() const { return revealed; }
bool Cell::isFlagged() const { return flagged; }

void Cell::toggleFlag() { if (!revealed) flagged = !flagged; }
void Cell::reveal() { if (!flagged) revealed = true; }

void Cell::setAdjacent(int n) { adjacentMines = n; }
int Cell::getAdjacent() const { return adjacentMines; }

char Cell::displayChar(bool revealAll = false) const {
    if (revealAll && mine) return '*';
    if (flagged) return 'F';
    if (!revealed) return ' ';
    if (mine) return '*';
    return adjacentMines == 0 ? '.' : '0' + adjacentMines;
}


void Minesweeper::placeMines() {
    srand(time(0));
    int placed = 0;
    while (placed < mines) {
        int x = rand() % rows;
        int y = rand() % cols;
        if (!grid[x][y].isMine()) {
            grid[x][y].setMine();
            placed++;
        }
    }
}

void Minesweeper::calculateAdjacency() {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j].isMine()) continue;
            int count = 0;
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    int nx = i + dx, ny = j + dy;
                    if (nx >= 0 && nx < rows && ny >= 0 && ny < cols && grid[nx][ny].isMine())
                        count++;
                }
            }
            grid[i][j].setAdjacent(count);
        }
    }
}

void Minesweeper::display(bool revealAll = false) {
    system("cls");
    cout << "\n   ";
    for (int j = 0; j < cols; j++) cout << "  " << j << " ";
    cout << "\n   +";
    for (int j = 0; j < cols; j++) cout << "---+";
    cout << "\n";

    for (int i = 0; i < rows; i++) {
        cout << " " << i << " |";
        for (int j = 0; j < cols; j++) {
            bool here = (i == cursorX && j == cursorY);
            char disp = grid[i][j].displayChar(revealAll);
            if (here)
                cout << "[" << disp << "]|";
            else
                cout << " " << disp << " |";
        }
        cout << "\n   +";
        for (int j = 0; j < cols; j++) cout << "---+";
        cout << "\n";
    }

    cout << "\nControls: W/A/S/D move | E = Reveal | F = Flag | Q = Quit\n";
}

void Minesweeper::move(char dir) {
    switch (dir) {
    case 'w': if (cursorX > 0) cursorX--; break;
    case 's': if (cursorX < rows - 1) cursorX++; break;
    case 'a': if (cursorY > 0) cursorY--; break;
    case 'd': if (cursorY < cols - 1) cursorY++; break;
    }
}

void Minesweeper::revealCell() {
    Cell& c = grid[cursorX][cursorY];
    if (c.isFlagged()) return;
    c.reveal();
    if (c.isMine()) {
        gameOver = true;
        win = false;
        return;
    }
    if (c.getAdjacent() == 0)
        floodReveal(cursorX, cursorY);
    checkWin();
}

void Minesweeper::floodReveal(int x, int y) {
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < rows && ny >= 0 && ny < cols) {
                Cell& n = grid[nx][ny];
                if (!n.isRevealed() && !n.isMine()) {
                    n.reveal();
                    if (n.getAdjacent() == 0)
                        floodReveal(nx, ny);
                }
            }
        }
    }
}

void Minesweeper::toggleFlag() {
    grid[cursorX][cursorY].toggleFlag();
}

void Minesweeper::checkWin() {
    for (auto& row : grid)
        for (auto& c : row)
            if (!c.isMine() && !c.isRevealed())
                return;
    win = true;
    gameOver = true;
}

void Minesweeper::play() {
    while (!gameOver) {
        display();
        char key = _getch();
        if (key == 'q') break;
        else if (key == 'w' || key == 'a' || key == 's' || key == 'd')
            move(key);
        else if (key == 'e')
            revealCell();
        else if (key == 'f')
            toggleFlag();
    }

    display(true);
    if (win)
        cout << "\n🎉 You cleared the field! GG!\n";
    else
        cout << "\n💥 You hit a mine! Game over.\n";
}

void Minesweeper::showLogo() {
    vector<string> logo = {
        "███╗   ███╗██╗███╗   ██╗███████╗███████╗",
        "████╗ ████║██║████╗  ██║██╔════╝██╔════╝",
        "██╔████╔██║██║██╔██╗ ██║█████╗  ███████╗",
        "██║╚██╔╝██║██║██║╚██╗██║██╔══╝  ╚════██║",
        "██║ ╚═╝ ██║██║██║ ╚████║███████╗███████║",
        "╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚══════╝╚══════╝",
        "           MINESWEEPER                  "
    };

#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    for (const string& line : logo) {
        cout << GREEN << line << RESET << endl;
        sleep_for_ms(100);

};

    }

void Minesweeper::start() {
        play();
        display(true);
        if (win)
            cout << "\nCongratulations! You cleared the minefield!\n";
        else
            cout << "\nBoom! You hit a mine. Game Over.\n";
    }
void Minesweeper::showRules() {
    cout << "Minesweeper Rules:\n";
    cout << "1. Uncover all cells that do not contain mines.\n";
    cout << "2. Use 'w', 'a', 's', 'd' to move the cursor.\n";
    cout << "3. Press 'e' to reveal a cell.\n";
    cout << "4. Press 'f' to flag/unflag a cell as a mine.\n";
    cout << "5. Avoid revealing mines!\n";
}
void Minesweeper::reset() {
    grid = vector<vector<Cell>>(rows, vector<Cell>(cols));
    cursorX = cursorY = 0;
    gameOver = false;
    win = false;
    placeMines();
    calculateAdjacency();
}