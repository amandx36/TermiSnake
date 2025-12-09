// Contain logic of snake code !!

#include <iostream>
#include <vector>  // data type
#include <fstream> // for reading and writing
#include <cstdlib> // for generating the random numbers + system calls for providing the all c library   cstdlib → rand()
#include <ctime>   // header file for generating the times     ctime → time()

using namespace std;

// for importing the function which is made in Another  file dude !!
extern char getInput();

struct Position
{
    int x;
    int y;
};

// snake class
class Snake
{
public:
    // vector to store the body of the snake
    vector<Position> body;

    // first the predefined direction
    char direction = 'd';

    // constructor for automatic calling  the snake body  formation
    Snake()
    {
        // starting position of snake
        body.push_back({10, 10});
    }

    // snake moving function !!!
    void move()
    {
        // defining the head and placing in position according to key pressed
        Position head = body[0];

        if (direction == 'w')
            head.y--;
        if (direction == 's')
            head.y++;
        if (direction == 'a')
            head.x--;
        if (direction == 'd')
            head.x++;

        // pacing the new head in front
        body.insert(body.begin(), head);

        // last wale  part ko remove kar de
        body.pop_back();
    }

    // grow function
    void grow()
    {
        // add the last body part dude
        Position tail = body.back();
        body.push_back(tail);
    }

    // self  collision check
    bool checkSelfCollision()
    {
        // getting the head postion
        Position head = body[0];

        int xHead = head.x;
        int yHead = head.y;

        // traversing to the whole body of snake to find collision occurs or not
        for (size_t i = 1; i < body.size(); i++)
        {
            Position segment = body[i];
            int segmentX = segment.x;
            int segmentY = segment.y;
            if (segmentX == xHead && segmentY == yHead)
                return true;
        }
        return false;
    }
};

/// making a class for the food !!
class Food
{
public:
    Position pos;
    // spanning the food in the random position !!
    void spawn(int w, int h)
    {
        pos.x = rand() % w;
        pos.y = rand() % h;
    }
};

// making the class for Games !!
class Games
{
public:
    int width, height;
    bool gameOver = false;
    int score = 0;
    int highScore = 0;
    int speed;

    // making the object for our
    Snake snake;
    Food food;

    // making the  constructor !!
    Games()
    {
        // initilizing the srand function for generating the random number !!
        srand(time(0));

        cout<<"Note Enter the width and height in range of 20 to 40 for better ui experience ";
        cout << "Board Width: ";
        cin >> width;

        cout << "Board Height: ";
        cin >> height;

        cout << "Speed (1 Slow - 5 Fast): ";
        cin >> speed;

        loadHighScore();

        food.spawn(width, height);
    }

    // input part taking the input from keyboard
    void input()
    {
        char key = getInput();

        if (key == 'w' || key == 'a' ||
            key == 's' || key == 'd')

            snake.direction = key;

        if (key == 'q')
            gameOver = true;
    }

    // Game update dude !!
    void update()
    {
        snake.move();
        wrapAround();

        if (snake.checkSelfCollision())
            gameOver = true;

        checkFood();
    }

    void wrapAround()
    {
        // "Snake ke real head ko ek short-name generate karke usko 'head' bol diya" "Aur & lagaya taaki changes copy mein nahi balki ORIGINAL mein jaaye"

        // auto :) detect the data type by own dude
        auto &head = snake.body[0];

        if (head.x < 0)
            head.x = width - 1;

        if (head.x >= width)
            head.x = 0;

        if (head.y < 0)
            head.y = height - 1;

        if (head.y >= height)
            head.y = 0;
    }

    // function to check whether the food is eaten or not just tell me dude !!
    void checkFood()
    {
        auto head = &snake.body[0];

        if (head->x == food.pos.x &&
            head->y == food.pos.y)
        {
            snake.grow();

            score += 10;

            food.spawn(width, height);
        }
    }

    // function for drawing the screen
    // work flow for that
    /*system("clear");        // Screen saaf

Draw top border        // ######

For each ROW (y):
   For each COLUMN (x):

        Check:
            Is snake here?
                YES → print "O"
                NO  → check food
                         YES → print "F"
                         NO → print space " "
New line

Draw bottom border
Print score
*/
    void draw()
    {
        system("clear"); // screen clear

        //  TOP BORDER
        for (int i = 0; i < width + 2; i++)
            cout << "#";

        cout << endl;

        //  GAME AREA
        for (int y = 0; y < height; y++)
        {
            cout << "#"; // Left border

            for (int x = 0; x < width; x++)
            {
                bool isSnakeHere = false;

                // Check if snake is here
                for (size_t i = 0; i < snake.body.size(); i++)
                {
                    Position part = snake.body[i];

                    if (part.x == x && part.y == y)
                    {
                        cout << "O"; // print snake
                        isSnakeHere = true;
                        break;
                    }
                }

                // ---- FOOD OR EMPTY ----
                if (isSnakeHere == false)
                {
                    if (food.pos.x == x && food.pos.y == y)
                        cout << "F"; // print food
                    else
                        cout << " "; // empty space
                }
            }

            cout << "#"; // Right border
            cout << endl;
        }

        //  BOTTOM BORDER
        for (int i = 0; i < width + 2; i++)
            cout << "#";

        cout << endl;

        //  SCORE
        cout << "Score: " << score;
        cout << "   High Score: " << highScore;

        cout << "\nPress Q to quit\n";
    }

    // function for saving the high score
    void saveHighScore()
    {
        if (score > highScore)
        {
            //ofstream :) to write in the file
            ofstream file("highscore.txt");
            file << score;
            file.close();
        }
    }

    // function for loading the highscore from file
    void loadHighScore()
    {
        // ifstream :) to load data from file !!
        ifstream file("highscore.txt");

        if (file.is_open())
        {
            file >> highScore;
            file.close();
        }
        else
        {
            highScore = 0; // Default value if file doesn't exist
        }
    }
};