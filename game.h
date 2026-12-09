#ifndef GAME_H
#define GAME_H

// Hangman gameplay: the drawing, difficulty, solo mode and
// 2-player pass-and-play mode.

#include <string>
#include <vector>

struct Scores
{
    int wins;      // solo mode
    int losses;    // solo mode
    int player1;   // 2-player mode
    int player2;   // 2-player mode
};

// Display the hangman based on remaining attempts (6 = empty gallows ... 0 = full figure)
void displayHangman(int attempts);

// Select difficulty level, returns the number of attempts (8, 6 or 4)
int selectDifficulty(const std::string& subtitle);

// Solo mode: the computer picks the word
void playSolo(const std::vector<std::string>& words, Scores& scores);

// 2-player mode: one player sets a hidden word, the other guesses it
void playTwoPlayer(Scores& scores);

#endif