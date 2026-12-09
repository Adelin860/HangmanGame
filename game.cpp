#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cctype>
#include <cstddef>

#include "game.h"
#include "console.h"

using namespace std;

const int MIN_WORD_LENGTH = 3;
const int MAX_WORD_LENGTH = 20;

// Display the hangman based on remaining attempts
void displayHangman(int attempts)
{
    switch (attempts)
    {
        case 6:
            cout << " +---+\n";
            cout << " |   |\n";
            cout << "     |\n";
            cout << "     |\n";
            cout << "     |\n";
            cout << "     |\n";
            break;

        case 5:
            cout << " +---+\n";
            cout << " |   |\n";
            cout << " O   |\n";
            cout << "     |\n";
            cout << "     |\n";
            cout << "     |\n";
            break;

        case 4:
            cout << " +---+\n";
            cout << " |   |\n";
            cout << " O   |\n";
            cout << " |   |\n";
            cout << "     |\n";
            cout << "     |\n";
            break;

        case 3:
            cout << " +---+\n";
            cout << " |   |\n";
            cout << " O   |\n";
            cout << "/|   |\n";
            cout << "     |\n";
            cout << "     |\n";
            break;

        case 2:
            cout << " +---+\n";
            cout << " |   |\n";
            cout << " O   |\n";
            cout << "/|\\  |\n";
            cout << "     |\n";
            cout << "     |\n";
            break;

        case 1:
            cout << " +---+\n";
            cout << " |   |\n";
            cout << " O   |\n";
            cout << "/|\\  |\n";
            cout << "/    |\n";
            cout << "     |\n";
            break;

        case 0:
            cout << " +---+\n";
            cout << " |   |\n";
            cout << " O   |\n";
            cout << "/|\\  |\n";
            cout << "/ \\  |\n";
            cout << "     |\n";
            break;
    }
}

// The drawing has 7 stages (6 = empty gallows ... 0 = full figure).
// This turns "attempts left" into the right stage for any difficulty,
// so Easy (8 attempts) and Hard (4 attempts) also draw correctly.
static int gallowsStage(int attempts, int maxAttempts)
{
    int wrong = maxAttempts - attempts;
    int partsDrawn; // 0..6

    if (wrong <= 0)
        partsDrawn = 0;
    else if (wrong >= maxAttempts)
        partsDrawn = 6;
    else
        partsDrawn = 1 + (wrong - 1) * 5 / (maxAttempts - 1);

    return 6 - partsDrawn;
}

// Display incorrect guesses
static void displayIncorrectGuesses(const vector<char>& guesses)
{
    cout << "Incorrect Guesses: ";

    if (guesses.empty())
    {
        cout << "None";
    }
    else
    {
        for (size_t i = 0; i < guesses.size(); i++)
        {
            cout << guesses[i] << " ";
        }
    }

    cout << endl;
}

// Display the current word
static void displayWord(const string& word)
{
    cout << "Word: ";

    for (size_t i = 0; i < word.length(); i++)
    {
        cout << word[i] << " ";
    }

    cout << endl;
}

// Select difficulty level
int selectDifficulty(const string& subtitle)
{
    vector<string> options;
    options.push_back("Easy   (8 attempts)");
    options.push_back("Medium (6 attempts)");
    options.push_back("Hard   (4 attempts)");

    switch (askMenu(subtitle, "Select Difficulty:", options))
    {
        case 1: return 8;
        case 2: return 6;
        case 3: return 4;
    }

    return 6;
}

static void printScoreboard(const Scores& scores, bool twoPlayer)
{
    cout << "\n========== SCOREBOARD ==========\n";

    if (twoPlayer)
    {
        cout << "Player 1: " << scores.player1 << endl;
        cout << "Player 2: " << scores.player2 << endl;
    }
    else
    {
        cout << "Wins:   " << scores.wins << endl;
        cout << "Losses: " << scores.losses << endl;
    }
}

static bool askYesNo(const string& prompt)
{
    cout << "\n" << prompt << flush;

    while (true)
    {
        string answer = readLine();

        if (answer.length() == 1)
        {
            char c = static_cast<char>(
                tolower(static_cast<unsigned char>(answer[0])));

            if (c == 'y')
                return true;
            if (c == 'n')
                return false;
        }

        cout << "Please enter y or n: " << flush;
    }
}

// Draw the whole game screen (gallows stays at the same place every turn)
static void drawGameFrame(const string& modeLabel, int attempts, int maxAttempts,
                   const string& guessedWord,
                   const vector<char>& incorrectGuesses,
                   const string& status)
{
    FrameBuffer frame;

    printHeader(modeLabel);
    cout << "\n";
    displayHangman(gallowsStage(attempts, maxAttempts));
    cout << "\n";
    displayWord(guessedWord);
    displayIncorrectGuesses(incorrectGuesses);
    cout << "Guesses Left: " << attempts << "/" << maxAttempts << endl;
    cout << "\n>> " << status << "\n\n";

    frame.show();
}

// Run one round of Hangman. Returns true if the word was solved.
static bool playRound(const string& secretWord, int maxAttempts,
               const string& modeLabel)
{
    string guessedWord(secretWord.length(), '_');

    vector<char> guessedLetters;
    vector<char> incorrectGuesses;

    int attempts = maxAttempts;
    string status = "Good luck!";

    while (attempts > 0 && guessedWord != secretWord)
    {
        drawGameFrame(modeLabel, attempts, maxAttempts,
                      guessedWord, incorrectGuesses, status);

        cout << "Guess a letter: " << flush;
        string input = readLine();

        // Validate input length
        if (input.length() != 1)
        {
            status = "Please enter exactly one letter.";
            continue;
        }

        char guess = static_cast<char>(
            tolower(static_cast<unsigned char>(input[0])));

        // Validate alphabetical character
        if (!isalpha(static_cast<unsigned char>(guess)))
        {
            status = "Invalid input. Enter an alphabetic letter.";
            continue;
        }

        // Check whether the letter was already guessed
        bool alreadyGuessed = false;

        for (size_t i = 0; i < guessedLetters.size(); i++)
        {
            if (guessedLetters[i] == guess)
            {
                alreadyGuessed = true;
                break;
            }
        }

        if (alreadyGuessed)
        {
            status = "You already guessed that letter!";
            continue;
        }

        guessedLetters.push_back(guess);

        // Check whether the guessed letter exists
        bool correctGuess = false;

        for (size_t i = 0; i < secretWord.length(); i++)
        {
            if (secretWord[i] == guess)
            {
                guessedWord[i] = guess;
                correctGuess = true;
            }
        }

        if (correctGuess)
        {
            status = string("Correct guess! '") + guess + "' is in the word.";
        }
        else
        {
            incorrectGuesses.push_back(guess);
            attempts--;
            status = string("Incorrect guess! There is no '") + guess + "'.";
        }
    }

    // Final screen of the round
    bool won = (guessedWord == secretWord);

    if (won)
        status = "Congratulations! You guessed \"" + secretWord + "\" correctly!";
    else
        status = "GAME OVER! The correct word was: " + secretWord;

    drawGameFrame(modeLabel, attempts, maxAttempts,
                  guessedWord, incorrectGuesses, status);

    return won;
}

// Solo mode: the computer picks the word
void playSolo(const vector<string>& words, Scores& scores)
{
    bool again = true;

    while (again)
    {
        int attempts = selectDifficulty("Mode: Solo vs Computer");
        string secretWord = words[rand() % words.size()];

        bool won = playRound(secretWord, attempts, "Mode: Solo vs Computer");

        if (won)
            scores.wins++;
        else
            scores.losses++;

        printScoreboard(scores, false);
        again = askYesNo("Play again? (y/n): ");
    }
}

static string playerName(int player)
{
    return player == 1 ? "Player 1" : "Player 2";
}

// Player enters a secret word. Typing is hidden and must be confirmed.
static string askSecretWord(int setter)
{
    ostringstream rules;
    rules << "Use letters only, " << MIN_WORD_LENGTH << " to "
          << MAX_WORD_LENGTH << " letters.";
    string message = rules.str();

    while (true)
    {
        {
            FrameBuffer frame;
            printHeader("Mode: 2-Player Pass-and-Play");
            cout << "\n" << playerName(setter) << ", enter your secret word.\n";
            cout << "(what you type is hidden)\n\n";
            cout << message << "\n\n";
            frame.show();
        }

        string word = readMasked("Secret word:  ");

        bool valid = (word.length() >= static_cast<size_t>(MIN_WORD_LENGTH) &&
                      word.length() <= static_cast<size_t>(MAX_WORD_LENGTH));

        for (size_t i = 0; valid && i < word.length(); i++)
        {
            if (!isalpha(static_cast<unsigned char>(word[i])))
                valid = false;
        }

        if (!valid)
        {
            ostringstream text;
            text << "Invalid word. Use letters only, " << MIN_WORD_LENGTH
                 << " to " << MAX_WORD_LENGTH << " letters.";
            message = text.str();
            continue;
        }

        string confirm = readMasked("Confirm word: ");

        if (confirm != word)
        {
            message = "The two entries did not match. Try again.";
            continue;
        }

        for (size_t i = 0; i < word.length(); i++)
            word[i] = static_cast<char>(
                tolower(static_cast<unsigned char>(word[i])));

        return word;
    }
}

// 2-player mode: one player sets the word, the other guesses it
void playTwoPlayer(Scores& scores)
{
    const string label = "Mode: 2-Player Pass-and-Play";
    int setter = 1;
    bool again = true;

    while (again)
    {
        int guesser = 3 - setter;

        int attempts = selectDifficulty(label);

        waitForEnter(label,
            playerName(guesser) + ", look away from the screen!\n" +
            playerName(setter) + " is about to type the secret word.");

        string secretWord = askSecretWord(setter);

        waitForEnter(label,
            "Word locked in!\n"
            "Pass the keyboard to " + playerName(guesser) + ".");

        bool solved = playRound(secretWord, attempts,
            "Mode: 2-Player | Guesser: " + playerName(guesser));

        if (solved)
        {
            if (guesser == 1) scores.player1++; else scores.player2++;
        }
        else
        {
            if (setter == 1) scores.player1++; else scores.player2++;
        }

        printScoreboard(scores, true);
        again = askYesNo("Play another round? (roles swap) (y/n): ");

        setter = 3 - setter; // swap roles
    }
}