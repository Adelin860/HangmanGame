#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cstddef>

#include "console.h"
#include "game.h"

using namespace std;

// Animated title screen shown once when the program starts
void showIntro()
{
    const string title = "HANGMAN";

    for (int step = 0; step <= 7; step++)
    {
        FrameBuffer frame;

        cout << "================================\n";
        cout << "   ";
        for (int i = 0; i < 7; i++)
            cout << (i < step ? title[i] : '_') << " ";
        cout << "\n";
        cout << "================================\n\n";

        // the figure is drawn piece by piece, stopping one piece short
        int partsDrawn = step * 5 / 7;
        displayHangman(6 - partsDrawn);

        cout << "\n";
        if (step == 7)
        {
            cout << "Guess the hidden word, letter by letter,\n";
            cout << "before the drawing is complete!\n";
        }
        else
        {
            cout << "\n\n";
        }

        frame.show();

        if (step < 7)
            pauseMs(280);
    }

    cout << "\nPress Enter to start...";
    readLine();
}

void showHowToPlay()
{
    FrameBuffer frame;
    printHeader("How to Play");
    cout << "\n";
    cout << "1. A secret word is hidden behind underscores.\n";
    cout << "2. Guess one letter at a time.\n";
    cout << "3. A right letter is revealed everywhere it\n";
    cout << "   appears. A wrong letter costs one attempt\n";
    cout << "   and adds a piece to the drawing.\n";
    cout << "4. Reveal the whole word before you run out\n";
    cout << "   of attempts to win.\n\n";
    cout << "Solo: the computer picks the word.\n\n";
    cout << "2-Player Pass-and-Play: one player types a\n";
    cout << "secret word (hidden as ****) and the other\n";
    cout << "player tries to solve it. Roles swap every\n";
    cout << "round. Solving earns the guesser a point;\n";
    cout << "failing earns the word-setter a point.\n\n";
    frame.show();

    cout << "Press Enter to go back...";
    readLine();
}

// Main function
int main()
{
    srand(static_cast<unsigned int>(time(0)));

    const char* wordArray[] = {
        "teacher",
        "computer",
        "programming",
        "engineer",
        "keyboard",
        "software",
        "science",
        "university",
        "technology",
        "development"
    };

    vector<string> words(wordArray,
        wordArray + sizeof(wordArray) / sizeof(wordArray[0]));

    Scores scores = {0, 0, 0, 0};

    showIntro();

    vector<string> menuOptions;
    menuOptions.push_back("Play vs Computer");
    menuOptions.push_back("2-Player Pass-and-Play");
    menuOptions.push_back("How to Play");
    menuOptions.push_back("Quit");

    bool running = true;

    while (running)
    {
        switch (askMenu("Main Menu", "What would you like to do?", menuOptions))
        {
            case 1:
                playSolo(words, scores);
                break;
            case 2:
                playTwoPlayer(scores);
                break;
            case 3:
                showHowToPlay();
                break;
            case 4:
                running = false;
                break;
        }
    }

    {
        FrameBuffer frame;
        printHeader("Thanks for playing!");
        cout << "\nFinal Score\n";
        cout << "  Solo:     " << scores.wins << " wins, "
             << scores.losses << " losses\n";
        cout << "  2-Player: Player 1 = " << scores.player1
             << ", Player 2 = " << scores.player2 << "\n\n";
        frame.show();
    }

    return 0;
}