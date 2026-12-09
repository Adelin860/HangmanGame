#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cstdio>
#include <cctype>
#include <cstddef>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

#include "console.h"

using namespace std;

// Wait a few milliseconds (used by the intro animation)
void pauseMs(int ms)
{
    cout.flush();
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(static_cast<useconds_t>(ms) * 1000);
#endif
}

// Wipe the console and put the cursor back at the top-left corner
void clearScreen()
{
    cout.flush();
#ifdef _WIN32
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;

    if (!GetConsoleScreenBufferInfo(console, &info))
    {
        cout << "\n\n"; // output is redirected, nothing to clear
        return;
    }

    DWORD cells = static_cast<DWORD>(info.dwSize.X) *
                  static_cast<DWORD>(info.dwSize.Y);
    DWORD written;
    COORD home = {0, 0};

    FillConsoleOutputCharacter(console, ' ', cells, home, &written);
    FillConsoleOutputAttribute(console, info.wAttributes, cells, home, &written);
    SetConsoleCursorPosition(console, home);
#else
    cout << "\033[2J\033[3J\033[H" << flush;
#endif
}

FrameBuffer::FrameBuffer()
    : oldBuf(cout.rdbuf(buffer.rdbuf())), shown(false)
{
}

FrameBuffer::~FrameBuffer()
{
    if (!shown)
        cout.rdbuf(oldBuf);
}

void FrameBuffer::show()
{
    cout.rdbuf(oldBuf);
    shown = true;
    clearScreen();
    cout << buffer.str() << flush;
}

// Read one line of normal input. Exits cleanly if the input is closed.
string readLine()
{
    string line;

    if (!getline(cin, line))
    {
        cout << "\n";
        exit(0);
    }

    size_t start = 0;
    while (start < line.length() &&
           isspace(static_cast<unsigned char>(line[start])))
        start++;

    size_t end = line.length();
    while (end > start &&
           isspace(static_cast<unsigned char>(line[end - 1])))
        end--;

    return line.substr(start, end - start);
}

// Read a line without showing it: every typed character appears as '*'
string readMasked(const string& prompt)
{
    cout << prompt << flush;
    string text;

#ifdef _WIN32
    while (true)
    {
        int ch = _getch();

        if (ch == '\r' || ch == '\n')
            break;

        if (ch == 3) // Ctrl+C
        {
            cout << "\n";
            exit(0);
        }

        if (ch == 0 || ch == 224) // arrow / function keys send two codes
        {
            _getch();
            continue;
        }

        if (ch == 8 || ch == 127) // backspace
        {
            if (!text.empty())
            {
                text.erase(text.length() - 1);
                cout << "\b \b" << flush;
            }
            continue;
        }

        if (isprint(ch) && text.length() < 30)
        {
            text += static_cast<char>(ch);
            cout << '*' << flush;
        }
    }
    cout << "\n";
#else
    if (!isatty(STDIN_FILENO))
    {
        // Input comes from a file or pipe, so there is nothing to hide
        cout << "\n";
        return readLine();
    }

    termios oldSettings;
    tcgetattr(STDIN_FILENO, &oldSettings);

    termios raw = oldSettings;
    raw.c_lflag &= ~(ICANON | ECHO | ISIG);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);

    while (true)
    {
        int ch = getchar();

        if (ch == EOF || ch == 3) // closed input or Ctrl+C
        {
            tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
            cout << "\n";
            exit(0);
        }

        if (ch == '\n' || ch == '\r')
            break;

        if (ch == 8 || ch == 127) // backspace
        {
            if (!text.empty())
            {
                text.erase(text.length() - 1);
                cout << "\b \b" << flush;
            }
            continue;
        }

        if (isprint(ch) && text.length() < 30)
        {
            text += static_cast<char>(ch);
            cout << '*' << flush;
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
    cout << "\n";
#endif

    return text;
}

// Same title banner at the top of every screen (always 4 lines)
void printHeader(const string& subtitle)
{
    cout << "================================\n";
    cout << "         H A N G M A N          \n";
    cout << "================================\n";
    cout << subtitle << "\n";
}

// Show a message on a clean screen and wait for Enter
void waitForEnter(const string& subtitle, const string& message)
{
    FrameBuffer frame;
    printHeader(subtitle);
    cout << "\n" << message << "\n\n";
    frame.show();

    cout << "Press Enter to continue...";
    readLine();
}

// Show a numbered menu on a clean screen and return the chosen number (1..n)
int askMenu(const string& subtitle, const string& heading,
            const vector<string>& options)
{
    string message;

    while (true)
    {
        FrameBuffer frame;
        printHeader(subtitle);
        cout << "\n" << heading << "\n";

        for (size_t i = 0; i < options.size(); i++)
            cout << (i + 1) << ". " << options[i] << "\n";

        cout << "\n" << message << "\n";
        frame.show();

        cout << "Enter your choice: " << flush;
        string line = readLine();

        istringstream parser(line);
        int choice;

        if (!(parser >> choice) || !(parser >> ws).eof())
        {
            message = "Invalid input. Enter a number.";
            continue;
        }

        if (choice < 1 || choice > static_cast<int>(options.size()))
        {
            ostringstream text;
            text << "Choose between 1 and " << options.size() << ".";
            message = text.str();
            continue;
        }

        return choice;
    }
}