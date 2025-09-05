A classic command-line Hangman game implemented in C++. This project is a simple yet fun word-guessing game where the player has a limited number of tries to guess a secret word before the hangman is complete.

Prerequisites

To compile and run this game, you will need a C++ compiler installed on your system. The code is standard and should work with most modern compilers.

Windows: MinGW-w64 (g++)

macOS: Xcode Command Line Tools (xcode-select --install)

Linux: build-essential (sudo apt-get install build-essential)

How to Compile and Run

Open a terminal or command prompt.

Navigate to the directory where you saved the hangman.cpp file.

Compile the code using the following command. This will create an executable file named hangman.

g++ hangman.cpp -o hangman

Run the game by executing the file you just created:

On Windows:

hangman.exe

On macOS and Linux:

./hangman

How to Play

Run the application from your terminal.

You will be shown a series of asterisks (*) representing the letters of the secret word.

Guess a letter by typing it into the console and pressing Enter.

If your guess is correct, the letter will be revealed in its correct position(s).

If your guess is incorrect, another part of the hangman will be drawn. You have 7 incorrect guesses.

The game ends when you either guess the word correctly or run out of tries. Good luck!
