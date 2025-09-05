#include <iostream>
#include <string>
#include <vector>
#include <random>    // For modern C++ random number generation
#include <algorithm> // For std::find

// --- Function Prototypes ---
void drawHangman(int wrongGuesses);
bool processPlayerGuess(char guess, const std::string& secretWord, std::string& guessedWord, std::string& missedLetters);

// --- Main Game Logic ---
int main() {
    // A vector is more flexible than a C-style array
    const std::vector<std::string> words = {
        "india", "acute", "nepal", "winch", "ghost",
        "soare", "crypt", "known", "heart", "music"
    };

    // Modern C++ random number generation (safer and more uniform than rand())
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<> distribution(0, words.size() - 1);
    const std::string secretWord = words[distribution(generator)];

    std::string guessedWord(secretWord.length(), '*');
    std::string missedLetters = "";
    int wrongGuesses = 0;
    const int MAX_TRIES = 7;

    // --- Game Introduction ---
    std::cout << "\n\nWelcome to Hangman!" << std::endl;
    std::cout << "Guess the secret five-letter word." << std::endl;
    std::cout << "You have " << MAX_TRIES << " chances to guess the word before the man is hanged." << std::endl;
    std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;

    // --- Main Game Loop ---
    while (wrongGuesses < MAX_TRIES && guessedWord != secretWord) {
        drawHangman(wrongGuesses);
        std::cout << "Secret Word: " << guessedWord << std::endl;
        std::cout << "Missed letters: " << missedLetters << std::endl;
        std::cout << "You have " << MAX_TRIES - wrongGuesses << " guesses left." << std::endl;
        std::cout << "Guess a letter: ";

        char playerGuess;
        std::cin >> playerGuess;
        playerGuess = tolower(playerGuess); // Standardize input to lowercase

        if (processPlayerGuess(playerGuess, secretWord, guessedWord, missedLetters)) {
            std::cout << "\nCorrect! '" << playerGuess << "' is in the word!" << std::endl;
        } else {
            std::cout << "\nSorry! '" << playerGuess << "' is not in the word." << std::endl;
            wrongGuesses++;
        }
    }

    // --- Game Over ---
    drawHangman(wrongGuesses);
    if (guessedWord == secretWord) {
        std::cout << "\nCongratulations! You guessed the word: " << secretWord << std::endl;
    } else {
        std::cout << "\nGame Over! You've been hanged." << std::endl;
        std::cout << "The secret word was: " << secretWord << std::endl;
    }

    return 0;
}

/**
 * @brief Processes the player's guess, updating the guessed word and missed letters.
 * @param guess The character guessed by the player.
 * @param secretWord The word the player is trying to guess.
 * @param guessedWord The current state of the word with asterisks for unknown letters.
 * @param missedLetters A string of letters the player has guessed that are not in the word.
 * @return True if the guess was correct (letter was found), false otherwise.
 */
bool processPlayerGuess(char guess, const std::string& secretWord, std::string& guessedWord, std::string& missedLetters) {
    bool isGuessCorrect = false;
    bool alreadyGuessed = (guessedWord.find(guess) != std::string::npos) || (missedLetters.find(guess) != std::string::npos);

    if (alreadyGuessed) {
        return false; // Already guessed, counts as an incorrect turn for simplicity.
    }

    bool letterFound = false;
    for (size_t i = 0; i < secretWord.length(); ++i) {
        if (secretWord[i] == guess) {
            guessedWord[i] = guess;
            letterFound = true;
        }
    }

    if (letterFound) {
        return true;
    } else {
        missedLetters += guess; // Add the incorrect guess to the list
        missedLetters += ' ';
        return false;
    }
}

/**
 * @brief Draws the state of the hangman based on the number of wrong guesses.
 * @param wrongGuesses The count of incorrect guesses made so far.
 */
void drawHangman(int wrongGuesses) {
    std::cout << "  +---+" << std::endl;
    std::cout << "  |   |" << std::endl;
    std::cout << "  |   " << (wrongGuesses > 0 ? "O" : "") << std::endl;
    std::cout << "  |  " << (wrongGuesses > 2 ? "/" : " ") << (wrongGuesses > 1 ? "|" : "") << (wrongGuesses > 3 ? "\\" : "") << std::endl;
    std::cout << "  |  " << (wrongGuesses > 4 ? "/" : "") << " " << (wrongGuesses > 5 ? "\\" : "") << std::endl;
    std::cout << "  |" << std::endl;
    std::cout << "=========" << std::endl;
}

