#include <iostream>
#include <unistd.h>
#include "input.cpp"
#include "logic.cpp"

using namespace std;

int main()
{
    Games game;

    setupInput();

    while (!game.gameOver)
    {
        game.draw();
        game.input();
        game.update();

        int delay = 200000 - (game.speed * 30000);
        if (delay < 50000)
            delay = 50000;

        usleep(delay);
    }

    game.saveHighScore();

    resetInput();  

    cout << "\nGAME OVER!\n";
    cout << "Final Score: " << game.score << endl;

    return 0;
}