// wordle.cpp

#include "wordle.h"

// --- Global Helper Function Implementation ---


#ifdef _WIN32
#include <windows.h>
#define CLEAR_CMD "cls"
#else
#include <unistd.h>
#define CLEAR_CMD "clear"
#endif

inline void clearScreen() {
    system(CLEAR_CMD);
}

// --- 1. Letter Class Implementation ---

Letter::Letter(char c) : character(toupper(c)), state(ColorState::UNKNOWN) {}
char Letter::getCharacter() const { return character; }
ColorState Letter::getState() const { return state; }
void Letter::setState(ColorState newState) { state = newState; }

void Letter::print() const {
    string colorCode;
    switch (state) {
        case ColorState::GREEN:
            colorCode = ANSI_COLOR_GREEN;
            break;
        case ColorState::YELLOW:
            colorCode = ANSI_COLOR_YELLOW;
            break;
        case ColorState::GRAY:
            colorCode = ANSI_COLOR_GRAY;
            break;
        default:
            colorCode = "\x1b[0m\x1b[37m"; 
            break;
    }
    
    cout << colorCode << " " << character << " " << ANSI_COLOR_RESET;
}

// --- 2. WordDictionary Class Implementation ---

void WordDictionary::loadWords() {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open " << filename 
                  << ". Ensure it's in the same directory." << endl;
        exit(1);
    }

    string word;
    while (file >> word) {
        if (word.length() == WORD_LENGTH) {
            transform(word.begin(), word.end(), word.begin(), ::toupper);
            validWords.push_back(word);
        }
    }
    if (validWords.empty()) {
        cerr << "Error: No 5-letter words found in " << filename << endl;
        exit(1);
    }
}

WordDictionary::WordDictionary() {
    loadWords();
    srand(time(0)); 
}

bool WordDictionary::isValidWord(const string& word) const {
    string upperWord = word;
    transform(upperWord.begin(), upperWord.end(), upperWord.begin(), ::toupper);
    return find(validWords.begin(), validWords.end(), upperWord) != validWords.end();
}

string WordDictionary::selectRandomWord() const {
    return validWords[rand() % validWords.size()];
}

// --- 3. Guess Class Implementation ---


Guess::Guess(const string& word) {
    if (word.length() == WORD_LENGTH) {
        for (char c : word) {
            letters.emplace_back(c);
        }
    } else {
        for (int i = 0; i < WORD_LENGTH; ++i) {
            letters.emplace_back(' '); 
        }
    }
}

bool Guess::checkAgainstSecret(const string& secret) {
    string mutableSecret = secret;
    string guessWord;
    for (const auto& l : letters) guessWord += l.getCharacter();

    // 1. Check for GREEN
    for (int i = 0; i < WORD_LENGTH; ++i) {
        if (letters[i].getCharacter() == mutableSecret[i]) {
            letters[i].setState(ColorState::GREEN);
            mutableSecret[i] = '#'; 
            guessWord[i] = '@';     
        }
    }

    // 2. Check for YELLOW and GRAY
    for (int i = 0; i < WORD_LENGTH; ++i) {
        if (letters[i].getState() == ColorState::UNKNOWN) { 
            size_t pos = mutableSecret.find(letters[i].getCharacter());
            if (pos != string::npos) {
                letters[i].setState(ColorState::YELLOW);
                mutableSecret[pos] = '#'; 
            } else {
                letters[i].setState(ColorState::GRAY);
            }
        }
    }
    
    return (guessWord == secret); 
}

const vector<Letter>& Guess::getLetters() const { return letters; }

// --- 4. ConsoleDisplay Class Implementation ---

void ConsoleDisplay::printHorizontalLine() const {
    cout << "+";
    for (int i = 0; i < WORD_LENGTH; ++i) {
        cout << "---" << "+";
    }
    cout << endl;
}

void ConsoleDisplay::drawBoard(const vector<Guess>& guesses, int currentGuessIndex, const string& currentInput) const {
    cout << "===== C++ CONSOLE WORDLE (" << MAX_GUESSES << " Guesses) =====\n\n";

    for (int i = 0; i < MAX_GUESSES; ++i) {
        printHorizontalLine();
        cout << "|";
        
        if (i < guesses.size()) {
            for (const auto& letter : guesses[i].getLetters()) {
                letter.print();
                cout << "|";
            }
        } else if (i == currentGuessIndex) {
            for (int j = 0; j < WORD_LENGTH; ++j) {
                char dispChar = (j < currentInput.length()) ? currentInput[j] : ' ';
                Letter currentLetter(dispChar);
                currentLetter.setState(ColorState::UNKNOWN); 
                currentLetter.print();
                cout << "|";
            }
        } else {
            for (int j = 0; j < WORD_LENGTH; ++j) {
                Letter empty(' '); 
                empty.print();
                cout << "|";
            }
        }
        cout << endl;
    }
    printHorizontalLine();
    cout << "\n";
}

string ConsoleDisplay::getGuess(int guessNum) const {
    string input;
    cout << "Guess " << guessNum + 1 << "/" << MAX_GUESSES << ": ";
    cin >> input; 
    transform(input.begin(), input.end(), input.begin(), ::toupper);
    return input;
}

void ConsoleDisplay::showMessage(const string& msg) const {
    cout << msg << endl;
}

// --- 5. Wordle Class Implementation ---

void Wordle::clearInputBuffer() {
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    cout << "\nPress ENTER to try again...";
    cin.get(); 
}

Wordle::Wordle() {
    secretWord = dictionary.selectRandomWord();
}

void Wordle::run() {
    clearScreen();

    while (previousGuesses.size() < MAX_GUESSES && !isGameWon) {
        
        clearScreen(); 
        disp.drawBoard(previousGuesses, previousGuesses.size(), ""); 

        string input;
        bool validInput = false;

        while (!validInput) {
            
            input = disp.getGuess(previousGuesses.size());

            if (input.length() != WORD_LENGTH) {
                disp.showMessage("Error: Guess must be exactly " + 
                                    to_string(WORD_LENGTH) + " letters.");
                clearInputBuffer();
                clearScreen(); 
                disp.drawBoard(previousGuesses, previousGuesses.size(), ""); 
            } else if (!dictionary.isValidWord(input)) {
                disp.showMessage("Error: Not a valid word in the dictionary.");
                clearInputBuffer();
                clearScreen();
                disp.drawBoard(previousGuesses, previousGuesses.size(), "");
            } else {
                validInput = true;
            }
        }

        Guess newGuess(input);
        isGameWon = newGuess.checkAgainstSecret(secretWord);
        previousGuesses.push_back(newGuess);
    }

    clearScreen();
    disp.drawBoard(previousGuesses, previousGuesses.size(), "");

    if (isGameWon) {
        disp.showMessage("\n*** CONGRATULATIONS! You won in " + 
                            to_string(previousGuesses.size()) + " guesses! ***\n");
    } else {
        disp.showMessage("\n*** GAME OVER! The word was: " + secretWord + " ***\n");
    }
}

void Wordle::display() const {
    disp.drawBoard(previousGuesses, previousGuesses.size(), "");
}

void showLogo(){
    string logo[] = {
" __          __               _ _        ",
" \\ \\        / /              | | |       ",
"  \\ \\  /\\  / /__  _ __   __ _| | | ___   ",
"   \\ \\/  \\/ / _ \\| '_ \\ / _` | | |/ _ \\  ",
"    \\  /\\  / (_) | | | | (_| | | |  __/  ",
"     \\/  \\/ \\___/|_| |_|\\__,_|_|_|\\___|  ",
"                                          ",
"              W O R D L E                 "
};
    clearScreen();
    for (const string& line : logo) {
        cout << ANSI_COLOR_GREEN <<line << endl;
        sleep_for_ms(100);
    }
    cout << "\n";
    sleep_for_ms(500);
}

void Wordle::start() {
    run();
}
void Wordle::showRules() {
    clearScreen();
    cout << "===== WORDLE RULES =====\n\n";
    cout << "1. You have " << MAX_GUESSES << " attempts to guess a " 
              << WORD_LENGTH << "-letter secret word.\n";
    cout << "2. After each guess, letters will be colored to indicate:\n";
    cout << "   - " << ANSI_COLOR_GREEN << "Green" << ANSI_COLOR_RESET 
              << ": Correct letter in the correct position.\n";
    cout << "   - " << ANSI_COLOR_YELLOW << "Yellow" << ANSI_COLOR_RESET 
              << ": Correct letter in the wrong position.\n";
    cout << "   - " << ANSI_COLOR_GRAY << "Gray" << ANSI_COLOR_RESET 
              << ": Letter not in the word.\n";
    cout << "3. Use these clues to deduce the secret word within your attempts.\n\n";
    cout << "Press ENTER to start the game...";
    cin.get(); 
}

void Wordle::reset() {
    previousGuesses.clear();
    isGameWon = false;
    secretWord = dictionary.selectRandomWord();
}