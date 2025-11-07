// main.cpp

#include "wordle_f.cpp"
#include <exception>

int main() {
    clearScreen(); 

    try {
        // Instantiate and run the GameEngine
        GameEngine game;
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}