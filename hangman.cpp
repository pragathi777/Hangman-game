#include <iostream>
#include <string>
#include <vector>
#include <random>   
#include <algorithm> 


void drawHangman(int wrongGuesses);
bool processPlayerGuess(char guess, const std::string& secretWord, std::string& guessedWord, std::string& missedLetters);

// --- Main Game Logic ---
int main() {
    
    const std::vector<std::string> words = {
        "india", "acute", "nepal", "winch", "ghost",
        "soare", "crypt", "known", "heart", "music"
    };

    // Modern C++ random number generation
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<> distribution(0, words.size() - 1);
    const std::string secretWord = words[distribution(generator)];

    std::string guessedWord(secretWord.length(), '*');
    std::string missedLetters = "";
    int wrongGuesses = 0;
    const int MAX_TRIES = 7;

   
    std::cout << "\n\nWelcome to Hangman!" << std::endl;
    std::cout << "Guess the secret five-letter word." << std::endl;
    std::cout << "You have " << MAX_TRIES << " chances to guess the word before the man is hanged." << std::endl;
    std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;


    while (wrongGuesses < MAX_TRIES && guessedWord != secretWord) {
        drawHangman(wrongGuesses);
        std::cout << "Secret Word: " << guessedWord << std::endl;
        std::cout << "Missed letters: " << missedLetters << std::endl;
        std::cout << "You have " << MAX_TRIES - wrongGuesses << " guesses left." << std::endl;
        std::cout << "Guess a letter: ";

        char playerGuess;
        std::cin >> playerGuess;
        playerGuess = tolower(playerGuess); 

        if (processPlayerGuess(playerGuess, secretWord, guessedWord, missedLetters)) {
            std::cout << "\nCorrect! '" << playerGuess << "' is in the word!" << std::endl;
        } else {
            std::cout << "\nSorry! '" << playerGuess << "' is not in the word." << std::endl;
            wrongGuesses++;
        }
    }

    
    drawHangman(wrongGuesses);
    if (guessedWord == secretWord) {
        std::cout << "\nCongratulations! You guessed the word: " << secretWord << std::endl;
    } else {
        std::cout << "\nGame Over! You've been hanged." << std::endl;
        std::cout << "The secret word was: " << secretWord << std::endl;
    }

    return 0;
}


bool processPlayerGuess(char guess, const std::string& secretWord, std::string& guessedWord, std::string& missedLetters) {
    bool isGuessCorrect = false;
    bool alreadyGuessed = (guessedWord.find(guess) != std::string::npos) || (missedLetters.find(guess) != std::string::npos);

    if (alreadyGuessed) {
        return false; 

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


void drawHangman(int wrongGuesses) {
    std::cout << "  +---+" << std::endl;
    std::cout << "  |   |" << std::endl;
    std::cout << "  |   " << (wrongGuesses > 0 ? "O" : "") << std::endl;
    std::cout << "  |  " << (wrongGuesses > 2 ? "/" : " ") << (wrongGuesses > 1 ? "|" : "") << (wrongGuesses > 3 ? "\\" : "") << std::endl;
    std::cout << "  |  " << (wrongGuesses > 4 ? "/" : "") << " " << (wrongGuesses > 5 ? "\\" : "") << std::endl;
    std::cout << "  |" << std::endl;
    std::cout << "=========" << std::endl;
}


