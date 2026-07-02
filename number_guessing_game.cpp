#include <iostream>
#include <random>
#include <limits>

int main() {
    // Set up random number generation (Mersenne Twister, seeded from hardware randomness)
    std::random_device rd;
    std::mt19937 gen(rd());

    const int LOW = 1;
    const int HIGH = 100;
    std::uniform_int_distribution<int> dist(LOW, HIGH);

    char playAgain = 'y';

    std::cout << "=====================================\n";
    std::cout << "   Welcome to the Number Guessing Game!\n";
    std::cout << "=====================================\n";

    while (playAgain == 'y' || playAgain == 'Y') {
        int secretNumber = dist(gen);
        int guess = 0;
        int attempts = 0;
        bool guessedCorrectly = false;

        std::cout << "\nI'm thinking of a number between " << LOW
                  << " and " << HIGH << ". Can you guess it?\n";

        while (!guessedCorrectly) {
            std::cout << "Enter your guess: ";

            // Handle invalid (non-numeric) input gracefully
            while (!(std::cin >> guess)) {
                if (std::cin.eof()) {
                    std::cout << "\nInput stream closed. Exiting game.\n";
                    return 0;
                }
                std::cout << "That's not a valid number. Try again: ";
                std::cin.clear(); // reset error flags
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }

            attempts++;

            if (guess < LOW || guess > HIGH) {
                std::cout << "Please guess a number within the range "
                          << LOW << "-" << HIGH << ".\n";
            } else if (guess < secretNumber) {
                std::cout << "Too low! Try again.\n";
            } else if (guess > secretNumber) {
                std::cout << "Too high! Try again.\n";
            } else {
                guessedCorrectly = true;
                std::cout << "\nCongratulations! You guessed it in "
                          << attempts << " attempt"
                          << (attempts == 1 ? "" : "s") << "!\n";
            }
        }

        std::cout << "\nWould you like to play again? (y/n): ";
        std::cin >> playAgain;
    }

    std::cout << "\nThanks for playing! Goodbye.\n";
    return 0;
}
