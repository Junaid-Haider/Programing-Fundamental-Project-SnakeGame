#include <iostream>    //   input/ouput purposes
#include <cstdlib>     //   for using rand() function to generate food at random position
#include <ctime>       //   to seed the random function
#include <conio.h>     //   to access kbhit and getch fuctions and for better keybord input handling
#include <windows.h>   //   for sleep functon to control game speed and control cursor movement and also for colors
#include <fstream>     //   for filehandling
#include <string>      //   for using strings in filehandling

using namespace std;

void color(int textcolor, int backgroundcolor) //for changing colors
{
    HANDLE hconsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hconsole, (backgroundcolor << 4) | textcolor);
}

const int WIDTH = 20;    //gameboard dimension/size
const int HEIGHT = 20;

bool gameOver;          //to check if game is over
int x, y, fruitX, fruitY, score;     //x,y are snake coordinates & fruitx,y are fruit coordinates & score is to store score when snake eats a fruit
string playername;    //username of player
int tailX[100], tailY[100];    //array to store snake tail segments
int nTail;      //keep track of current snake length
enum eDirectionMode { STOP = 0, LEFT, RIGHT, UP, DOWN };    //defines possible movement directions of snake
eDirectionMode dir;   //track current direction of snake
time_t start_time,end_time;    //to calculate time taken by user to play the game
double total_time;


void gotoxy(int x, int y) {    
/*moves console cursor to a new position to redraw game environment and
 coord.X and coord.Y provides the coordinates where cursor should be moved*/    
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);  //make a reference/handle for cursor to moved by getting coordinates from coord
}

void hideCursor() {    //to control size and visibility of cursor to avoid blinking in game and enhance its visibility
    CONSOLE_CURSOR_INFO cursor;
    cursor.dwSize = 100;
    cursor.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);
}

void Setup() {   //initializes the game by setting everything(snake,score,fruit etc.)
    gameOver = false;
    dir = RIGHT;  //snake will start moving right automatically at start
    x = WIDTH / 2;
    y = HEIGHT / 2;
    srand(time(0));
    fruitX = rand() % WIDTH;
    fruitY = rand() % HEIGHT;
    score = 0;
    nTail = 0;
    hideCursor();
}

void Draw(string playername) {   //it will draw game's envronment,boarders,snake,fruit etc

    gotoxy(0, 0);
    color(2,2);
    for (int i = 0; i < WIDTH + 2; i++)  //top border
        cout << " ";
    cout << endl;
    // Game area
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) 
        {
            if (j == 0)  //left border
                cout << " ";
            color(4,9);    
            if (i == y && j == x)  //snake head
                cout << "o";    
            else if (i == fruitY && j == fruitX)   //fruit
            {   
                color(4,4);
                cout << " ";
            }    
            else  //snake tail
            {   
                color(3,3);
                bool printTail = false;
                for (int k = 0; k < nTail; k++) 
                {
                    if (tailX[k] == j && tailY[k] == i) 
                    {
                        cout << " ";
                        printTail = true;
                    }
                }
                if (!printTail)  //empty space if none of conditions met
                {
                    color(7,7);
                    cout << " ";
                }    
            }
            color(2,2);
            if (j == WIDTH - 1)  //right border
                cout << " ";
        }
        cout << endl;
    }
    for (int i = 0; i < WIDTH + 2; i++)   //bottom border
        cout << " ";
    cout << endl;
    color(4,7);
    cout << "Player Name: " << playername << endl;  //displaying playername
    cout << "Score: " << score << endl;   //updating score
    cout << "Use Arrow Keys or WASD to move | X to quit" << endl;
}

void Input() {   //to control and handle keyboad inputs and snake movements
    if (_kbhit())   //game will process only if a key is pressed
    {
        int ch = _getch();  //will read if user press a key and returns its ASCII value(even when enter is not pressed)
        switch (ch)   //handle input keys
        {
            case 224:  //will tell that a special 2-byte key is pressed
                ch = _getch();
                switch (ch) {   //Arrow keys(if is used so that snake will not directly move in opposite direction)
                    case 75:  //left arrow
                        if (dir != RIGHT) 
                            dir = LEFT;
                        break;
                    case 77:  //right arrow
                        if (dir != LEFT)
                            dir = RIGHT;
                        break;
                    case 72:  //up arrow
                        if (dir != DOWN) 
                            dir = UP;
                        break;
                    case 80:  //down arrow
                        if (dir != UP) 
                            dir = DOWN;
                        break;
                }
                break;
            //WASD keys
            case 'a':   
                if (dir != RIGHT) 
                    dir = LEFT;
                break;
            case 'd':
                if (dir != LEFT) 
                    dir = RIGHT;
                break;
            case 'w':
                if (dir != DOWN) 
                    dir = UP;
                break;
            case 's':
                if (dir != UP) 
                    dir = DOWN;
                break;
            case 'x':  //x & ESC for direct game terminaton
            case 27:  
                gameOver = true;
                break;
        }
    }
}

void Logic() 
/*contain all logic of game(moving snake,gameover on hitting walls 
  and bitting itself,score and size increase on eating fruits etc.)*/
{
    int prevX = tailX[0];  //store position of snake's head
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;
    
    for (int i = 1; i < nTail; i++)   //updating and moving each snake segment to next step
    {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    
    switch (dir)   //moving snake
    {
        case LEFT:
            x--;
            break;
        case RIGHT:
            x++;
            break;
        case UP:
            y--;
            break;
        case DOWN:
            y++;
            break;
        default:
            break;
    }
    
    if (x >= WIDTH || x < 0 || y >= HEIGHT || y < 0)   //wall collision
        gameOver = true;
    for (int i = 0; i < nTail; i++)    //tail collision
    {
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;
    }
    if (x == fruitX && y == fruitY)    //score and size increase on eating fruit
    {
        score+=10;
        fruitX = rand() % WIDTH;
        fruitY = rand() % HEIGHT;
        nTail++; 
    }
}

void savescores()      //for saving All scores
{
    ofstream out("scores.txt" , ios::app);
    out<<"Player name: "<<playername<<"      score: "<<score<<endl;
}

void savehighscores()     //for saving top 3 scores
{
    string wordname,wordplayer,name,wordscore;   //variables to store words in allscores file
    int pscore;
    string p1="w",p2="w",p3="w";
    int max1=0,max2=0,max3=0;
    ifstream scorefile("scores.txt");
    ofstream hsfile("highscores.txt");
    while(!scorefile.eof())
    {
        scorefile>>wordplayer>>wordname>>name>>wordscore>>pscore;
        if(pscore>max1)
        {
            p3=p2;
            max3=max2;
            p2=p1;
            max2=max1;
            p1=name;
            max1=pscore;
        }
        else if(pscore>max2)
        {
            p3=p2;
            max3=max2;
            p2=name;
            max2=pscore;
        }
        else if(pscore>max3)
        {
            p3=name;
            max3=pscore;
        }
    }
    hsfile<<"Player name: "<<p1<<"     score: "<<max1<<endl;
    hsfile<<"Player name: "<<p2<<"     score: "<<max2<<endl;
    hsfile<<"Player name: "<<p3<<"     score: "<<max3<<endl;
}

void showscores()     //displaying all scores
{
    string filedata;
    ifstream scorefile("scores.txt");
    while(!scorefile.eof())
    {
        getline(scorefile,filedata);
        cout<<filedata<<endl;
    }
}

void showhighscores()    //displaying highscores
{
    string filedata;
    ifstream scorefile("highscores.txt");
    while(!scorefile.eof())
    {
        getline(scorefile,filedata);
        cout<<filedata<<endl;
    }
}

int main() {
    system("cls");
    system("Color 74");
    int choice;
    cout<<endl<<endl<<endl<<endl<<endl<<endl;
    cout<<"*******************************************************************************************************************************************************"<<endl;
    cout<<"*******************************************************************************************************************************************************"<<endl;
    cout<<"*******************************************************************************************************************************************************"<<endl;
    cout<<"*******************************************************************************************************************************************************"<<endl;
    cout<<"*******************************************************************************************************************************************************"<<endl;
    cout<<"**********************************************************___________________________******************************************************************"<<endl;
    cout<<"*********************************************************|                           |*****************************************************************"<<endl;
    cout<<"*********************************************************|   Welcome to Snake Game   |*****************************************************************"<<endl;
    cout<<"*********************************************************|    Enter 1-Start Game     |*****************************************************************"<<endl;
    cout<<"*********************************************************|    Enter 2-All Scores     |*****************************************************************"<<endl;
    cout<<"*********************************************************|    Enter 3-HighScores     |*****************************************************************"<<endl;
    cout<<"*********************************************************|    Enter 4-To Exit        |*****************************************************************"<<endl;
    cout<<"*********************************************************|___________________________|*****************************************************************"<<endl;
    cout<<"**********************************************************                           ******************************************************************"<<endl;
    cout<<"*******************************************************************************************************************************************************"<<endl;
    cout<<"*******************************************************************************************************************************************************"<<endl;
    cout<<"*******************************************************************************************************************************************************"<<endl;
    cout<<"*******************************************************************************************************************************************************"<<endl;
    cout<<endl<<endl<<"Enter a number to perform the action you want: ";
    cin>>choice;
    system("cls");
    system("Color 74");
    switch(choice)
    {
        case 1:
        {
            char tryagain='y';
            while(tryagain=='y')
            {
                system("cls");
                cout<<"Enter your player name :";
                cin>>playername;
                system("cls");
                start_time=time(0);
                Setup();
                while (!gameOver)   //loop to keep game running until gameover
                {   
                    Draw(playername);
                    Input();
                    Logic();
                    Sleep(150);  //Adjusting game speed
                }
                end_time=time(0);
                total_time=difftime(end_time,start_time);
                //game over screen
                system("cls");
                cout << "Game Over!" << endl;
                cout << "Final Score: " << score << endl;
                cout<<"Time Taken: "<<total_time<<"s"<<endl;
                savescores();
                savehighscores();
                cout<<"Do you want to try again(y/n): ";
                cin>>tryagain;
            }
            break;
        }
        case 2:
        {
            showscores();
            exit(1);
        }
        case 3:
        {
            showhighscores();
            exit(2);
        }
        case 4:
        {
            cout<<"Exited Successfully.";
            exit(3);
        }
        default:
            cout<<"Invalid Input!.Please enter a valid input.";
            exit(4);
    }
    return 0;
}