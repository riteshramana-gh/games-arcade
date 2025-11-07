// wordle.h

#ifndef WORDLE_H
#define WORDLE_H


#include "../neededheaders.h"

// --- Configuration ---
#define ANSI_COLOR_GREEN    "\x1b[42m\x1b[30m"
#define ANSI_COLOR_YELLOW   "\x1b[43m\x1b[30m"
#define ANSI_COLOR_GRAY     "\x1b[47m\x1b[30m"
#define ANSI_COLOR_RESET    "\x1b[0m"
#define WORD_LENGTH 5
#define MAX_GUESSES 5

// --- Global Helper Function ---
void clearScreen();

// --- 1. Letter Class ---

#undef GRAY
#undef YELLOW
#undef GREEN
#undef UNKNOWN


enum class ColorState { GRAY, YELLOW, GREEN, UNKNOWN };

class Letter {
private:
    char character;
    ColorState state;

public:
    Letter(char c = ' ');
    char getCharacter() const;
    ColorState getState() const;
    void setState(ColorState newState);
    void print() const;
};

// --- 2. WordDictionary Class ---

class WordDictionary {
private:
    std::vector<std::string> validWords;
    const std::string filename = "wordle.txt";
    void loadWords();

public:
    WordDictionary();
    bool isValidWord(const std::string& word) const;
    std::string selectRandomWord() const;
};

// --- 3. Guess Class ---

class Guess {
private:
    std::vector<Letter> letters;

public:
    Guess(const std::string& word = "");
    bool checkAgainstSecret(const std::string& secret);
    const std::vector<Letter>& getLetters() const;
};

// --- 4. ConsoleDisplay Class ---

class ConsoleDisplay {
private:
    void printHorizontalLine() const;
    void clearInputBuffer();

public:
    void drawBoard(const std::vector<Guess>& guesses, int currentGuessIndex, const std::string& currentInput) const;
    std::string getGuess(int guessNum) const;
    void showMessage(const std::string& msg) const;
};

// --- 5. GameEngine Class ---

class Wordle : public Game {
private:
    WordDictionary dictionary;
    ConsoleDisplay disp;
    std::string secretWord;
    std::vector<Guess> previousGuesses;
    bool isGameWon = false;
    void clearInputBuffer();

public:
    Wordle();
    void run();
    void display() const override;

    void showLogo() override;
    void start() override;
    void showRules() override;
    void reset() override;
    string getName() const override { return "Wordle"; }
};

#endif // WORDLE_H