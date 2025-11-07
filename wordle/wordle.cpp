// wordle.cpp

#include "wordle.h"

// --- Global Helper Function Implementation ---

void clearScreen() {
    #ifdef _WIN32
        system("cls"); 
    #else
        system("clear");
    #endif
}

// --- 1. Letter Class Implementation ---

Letter::Letter(char c) : character(std::toupper(c)), state(ColorState::UNKNOWN) {}
char Letter::getCharacter() const { return character; }
ColorState Letter::getState() const { return state; }
void Letter::setState(ColorState newState) { state = newState; }

void Letter::print() const {
    std::string colorCode;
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
    
    std::cout << colorCode << " " << character << " " << ANSI_COLOR_RESET;
}

// --- 2. WordDictionary Class Implementation ---

void WordDictionary::loadWords() {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filename 
                  << ". Ensure it's in the same directory." << std::endl;
        exit(1);
    }

    std::string word;
    while (file >> word) {
        if (word.length() == WORD_LENGTH) {
            std::transform(word.begin(), word.end(), word.begin(), ::toupper);
            validWords.push_back(word);
        }
    }
    if (validWords.empty()) {
        std::cerr << "Error: No 5-letter words found in " << filename << std::endl;
        exit(1);
    }
}

WordDictionary::WordDictionary() {
    loadWords();
    std::srand(std::time(0)); 
}

bool WordDictionary::isValidWord(const std::string& word) const {
    std::string upperWord = word;
    std::transform(upperWord.begin(), upperWord.end(), upperWord.begin(), ::toupper);
    return std::find(validWords.begin(), validWords.end(), upperWord) != validWords.end();
}

std::string WordDictionary::selectRandomWord() const {
    return validWords[std::rand() % validWords.size()];
}

// --- 3. Guess Class Implementation ---


Guess::Guess(const std::string& word) {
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

bool Guess::checkAgainstSecret(const std::string& secret) {
    std::string mutableSecret = secret;
    std::string guessWord;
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
            if (pos != std::string::npos) {
                letters[i].setState(ColorState::YELLOW);
                mutableSecret[pos] = '#'; 
            } else {
                letters[i].setState(ColorState::GRAY);
            }
        }
    }
    
    return (guessWord == secret); 
}

const std::vector<Letter>& Guess::getLetters() const { return letters; }

// --- 4. ConsoleDisplay Class Implementation ---

void ConsoleDisplay::printHorizontalLine() const {
    std::cout << "+";
    for (int i = 0; i < WORD_LENGTH; ++i) {
        std::cout << "---" << "+";
    }
    std::cout << std::endl;
}

void ConsoleDisplay::drawBoard(const std::vector<Guess>& guesses, int currentGuessIndex, const std::string& currentInput) const {
    std::cout << "===== C++ CONSOLE WORDLE (" << MAX_GUESSES << " Guesses) =====\n\n";

    for (int i = 0; i < MAX_GUESSES; ++i) {
        printHorizontalLine();
        std::cout << "|";
        
        if (i < guesses.size()) {
            for (const auto& letter : guesses[i].getLetters()) {
                letter.print();
                std::cout << "|";
            }
        } else if (i == currentGuessIndex) {
            for (int j = 0; j < WORD_LENGTH; ++j) {
                char dispChar = (j < currentInput.length()) ? currentInput[j] : ' ';
                Letter currentLetter(dispChar);
                currentLetter.setState(ColorState::UNKNOWN); 
                currentLetter.print();
                std::cout << "|";
            }
        } else {
            for (int j = 0; j < WORD_LENGTH; ++j) {
                Letter empty(' '); 
                empty.print();
                std::cout << "|";
            }
        }
        std::cout << std::endl;
    }
    printHorizontalLine();
    std::cout << "\n";
}

std::string ConsoleDisplay::getGuess(int guessNum) const {
    std::string input;
    std::cout << "Guess " << guessNum + 1 << "/" << MAX_GUESSES << ": ";
    std::cin >> input; 
    std::transform(input.begin(), input.end(), input.begin(), ::toupper);
    return input;
}

void ConsoleDisplay::showMessage(const std::string& msg) const {
    std::cout << msg << std::endl;
}

// --- 5. Wordle Class Implementation ---

void Wordle::clearInputBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "\nPress ENTER to try again...";
    std::cin.get(); 
}

Wordle::Wordle() {
    secretWord = dictionary.selectRandomWord();
}

void Wordle::run() {
    clearScreen();

    while (previousGuesses.size() < MAX_GUESSES && !isGameWon) {
        
        clearScreen(); 
        disp.drawBoard(previousGuesses, previousGuesses.size(), ""); 

        std::string input;
        bool validInput = false;

        while (!validInput) {
            
            input = disp.getGuess(previousGuesses.size());

            if (input.length() != WORD_LENGTH) {
                disp.showMessage("Error: Guess must be exactly " + 
                                    std::to_string(WORD_LENGTH) + " letters.");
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
                            std::to_string(previousGuesses.size()) + " guesses! ***\n");
    } else {
        disp.showMessage("\n*** GAME OVER! The word was: " + secretWord + " ***\n");
    }
}

void Wordle::display() const {
    disp.drawBoard(previousGuesses, previousGuesses.size(), "");
}
void Wordle::start() {
    run();
}
void Wordle::showRules() {
    clearScreen();
    std::cout << "===== WORDLE RULES =====\n\n";
    std::cout << "1. You have " << MAX_GUESSES << " attempts to guess a " 
              << WORD_LENGTH << "-letter secret word.\n";
    std::cout << "2. After each guess, letters will be colored to indicate:\n";
    std::cout << "   - " << ANSI_COLOR_GREEN << "Green" << ANSI_COLOR_RESET 
              << ": Correct letter in the correct position.\n";
    std::cout << "   - " << ANSI_COLOR_YELLOW << "Yellow" << ANSI_COLOR_RESET 
              << ": Correct letter in the wrong position.\n";
    std::cout << "   - " << ANSI_COLOR_GRAY << "Gray" << ANSI_COLOR_RESET 
              << ": Letter not in the word.\n";
    std::cout << "3. Use these clues to deduce the secret word within your attempts.\n\n";
    std::cout << "Press ENTER to start the game...";
    std::cin.get(); 
}

void Wordle::reset() {
    previousGuesses.clear();
    isGameWon = false;
    secretWord = dictionary.selectRandomWord();
}