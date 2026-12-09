#ifndef CONSOLE_H
#define CONSOLE_H

// Terminal helpers shared by the whole game: clean screen redraws,
// line input, hidden (masked) input, and simple menus.

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Wait a few milliseconds (used by the intro animation)
void pauseMs(int ms);

// Wipe the console and put the cursor back at the top-left corner
void clearScreen();

// Collects everything printed while it exists, then clears the screen
// and prints the whole frame in one go. This keeps redraws flicker-free
// and lets the display functions be reused unchanged.
class FrameBuffer
{
public:
    FrameBuffer();
    ~FrameBuffer();
    void show();

private:
    FrameBuffer(const FrameBuffer&);            // not copyable
    FrameBuffer& operator=(const FrameBuffer&);

    std::ostringstream buffer;
    std::streambuf* oldBuf;
    bool shown;
};

// Read one line of normal input. Exits cleanly if the input is closed.
std::string readLine();

// Read a line without showing it: every typed character appears as '*'
std::string readMasked(const std::string& prompt);

// Same title banner at the top of every screen (always 4 lines)
void printHeader(const std::string& subtitle);

// Show a message on a clean screen and wait for Enter
void waitForEnter(const std::string& subtitle, const std::string& message);

// Show a numbered menu on a clean screen and return the chosen number (1..n)
int askMenu(const std::string& subtitle, const std::string& heading,
            const std::vector<std::string>& options);

#endif