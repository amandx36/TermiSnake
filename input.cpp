// this file is for reading the input from keyboard

#include <termios.h> // for control the terminal behavior like enter, echo key and much more !!
#include <unistd.h>  // header file for reading the input from keyboard
#include <fcntl.h>   // making input nonblocking because cin freeze once it get the input to take the input for infinitely times until the game ends

// making the function for controling the behaviour of terminal in real time dude


void setupInput()
{
    termios settings;
    // to get the terminal settings i use tcgetattr
    tcgetattr(STDIN_FILENO, &settings);

    // turning off the icanon and echo
    // icanon :) anything we take the input than need to press enter so disable it
    // echo  :)  for stop showing the typed character

    settings.c_lflag &= ~(ICANON | ECHO);

    // apply the new settings
    tcsetattr(STDIN_FILENO, TCSANOW, &settings);

    // make keyboard reading non-blocking words
    // program did not freeze if no key board is pressed
    fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);
    // O_NONBLOCK = Non-Blocking Mode 
    // F_SETFL = Set File Flags to set how the files behaves 
    // STDIN_FILENO means standard input file number. 
}

// FUNCTION FOR GETTING INPUT WITHOUT FREEZING

char getInput()
{
    char key; // variable to store the key

    if (read(STDIN_FILENO, &key, 1) == 1)
    {
        // A key was pressed — return it
        return key;
    }

    // if no key pressed  return 0
    return 0;
}

void resetInput()
{
    termios settings;
    tcgetattr(STDIN_FILENO, &settings);

    settings.c_lflag |= (ICANON | ECHO);

    tcsetattr(STDIN_FILENO, TCSANOW, &settings);
}