
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <raylib.h>
using namespace std;

Picture img;

bool block_stopped = false;

double fall_timer = 0;
double fall_delay = 0.5;

int score = 0;

const int ROWS = 25;
const int COLS = 15;

int board[ROWS][COLS] = {0};

int shapes[7][4][2] = {
    {
        {0,0},
        {0,1},
        {0,2},
        {0,3}
    },

    {
        {0,0},
        {0,1},
        {1,0},
        {1,1}
    },

    {
        {0,0},
        {0,1},
        {0,2},
        {1,1}
    },

    {
        {0,0},
        {1,0},
        {2,0},
        {2,1}
    },

    {
        {0,1},
        {1,1},
        {2,0},
        {2,1}
    },

    {
        {0,1},
        {0,2},
        {1,0},
        {1,1}
    },

    {
        {0,0},
        {0,1},
        {1,1},
        {1,2}
    }

};

int selected_block = 1;

int block_x = 6;
int block_y = 0;
///////////////////////////////////////////////
bool can_place(int new_x, int new_y)
{
    int i = 0;
    while (i < 4)
    {
        int row = new_y + shapes[selected_block][i][0];
        int col = new_x + shapes[selected_block][i][1];

        if (row < 0 || row >= ROWS ||
            col < 0 || col >= COLS)
        {
            return false;
        }

        if (board[row][col] == 1)
        {
            return false;
        }

        i++;
    }

    return true;
}
////////////////////////////////////////////////////
void draw_label(Picture &screen, int width, int height,
                Color background, const char *label_text,
                int textX, int textY, int fontSize,
                Color textColor, int screenX, int screenY,
                int &r, int &c)
{
    Image label = GenImageColor(width, height, background);

    ImageDrawText(&label, label_text,
                  textX, textY, fontSize, textColor);

    Color *pixels = LoadImageColors(label);

    r = 0;

    while (r < height)
    {
        c = 0;

        while (c < width)
        {
            int x = screenX + c;
            int y = screenY + r;

            if (x >= 0 && x < screen.W &&
                y >= 0 && y < screen.H)
            {
                Color pixel = pixels[r * width + c];

                screen.pic[y][x][0] = pixel.r;
                screen.pic[y][x][1] = pixel.g;
                screen.pic[y][x][2] = pixel.b;
            }

            c++;
        }

        r++;
    }

    UnloadImageColors(pixels);
    UnloadImage(label);
}
////////////////////////////////////////////////////
void draw_board()
{
    int cell_size = 27;

    int start_x = 280;
    int start_y = 22;

    int y = 0;

    while (y < ROWS)
    {
        int x = 0;

        while (x < COLS)
        {
            int px = start_x + x * cell_size;
            int py = start_y + y * cell_size;

            int r = 30;
            int g = 30;
            int b = 30;

            if (board[y][x] == 1)
            {
                r = 100;
                g = 200;
                b = 255;
            }

            int i = py;

            while (i < py + cell_size - 1)
            {
                int j = px;

                while (j < px + cell_size - 1)
                {
                    img.pic[i][j][0] = r;
                    img.pic[i][j][1] = g;
                    img.pic[i][j][2] = b;

                    j++;
                }

                i++;
            }

            x++;
        }

        y++;
    }
}
//////////////////////////////////////////////////////////////////////////////////
void draw_block()
{
    int cell_size = 27;

    int start_x = 280;
    int start_y = 22;

    int i = 0;

    while (i < 4)
    {
        int x = start_x +
                (block_x + shapes[selected_block][i][1]) * cell_size;

        int y = start_y +
                (block_y + shapes[selected_block][i][0]) * cell_size;

        int j = y;

        while (j < y + cell_size - 1)
        {
            int k = x;

            while (k < x + cell_size - 1)
            {
                img.pic[j][k][0] = 0;
                img.pic[j][k][1] = 255;
                img.pic[j][k][2] = 255;

                k++;
            }

            j++;
        }

        i++;
    }
}
//////////////////////////////////////////////////////////////////////
void rotate_block()
{
    int rotated[4][2];
    int original[4][2];

    int min_row = 1000;
    int min_col = 1000;

    int i = 0;

    while (i < 4)
    {
        original[i][0] = shapes[selected_block][i][0];
        original[i][1] = shapes[selected_block][i][1];

        rotated[i][0] = shapes[selected_block][i][1];
        rotated[i][1] = -shapes[selected_block][i][0];

        if (rotated[i][0] < min_row)
        {
            min_row = rotated[i][0];
        }

        if (rotated[i][1] < min_col)
        {
            min_col = rotated[i][1];
        }

        i++;
    }

    i = 0;

    while (i < 4)
    {
        rotated[i][0] -= min_row;
        rotated[i][1] -= min_col;

        i++;
    }

    i = 0;

    while (i < 4)
    {
        shapes[selected_block][i][0] = rotated[i][0];
        shapes[selected_block][i][1] = rotated[i][1];

        i++;
    }

    if (!can_place(block_x, block_y))
    {
        i = 0;

        while (i < 4)
        {
            shapes[selected_block][i][0] = original[i][0];
            shapes[selected_block][i][1] = original[i][1];

            i++;
        }
    }
}
//////////////////////////////////////////////////////////////////////
void clear_rows()
{
    int cleared = 0;

    int y = ROWS - 1;

    while (y >= 0)
    {
        bool full = true;

        int x = 0;

        while (x < COLS)
        {
            if (board[y][x] == 0)
            {
                full = false;
                break;
            }

            x++;
        }

        if (full)
        {
            int row = y;

            while (row > 0)
            {
                int col = 0;

                while (col < COLS)
                {
                    board[row][col] = board[row - 1][col];

                    col++;
                }

                row--;
            }

            int col = 0;

            while (col < COLS)
            {
                board[0][col] = 0;

                col++;
            }

            cleared++;
        }
        else
        {
            y--;
        }
    }

    if (cleared == 1)
    {
        score += 100;
    }
    else if (cleared == 2)
    {
        score += 300;
    }
    else if (cleared == 3)
    {
        score += 500;
    }
    else if (cleared == 4)
    {
        score += 800;
    }
}
//////////////////////////////////////////////////////////////////////
int main()
{
    img.W = 1000;
    img.H = 720;

    srand(time(0));

    selected_block = rand() % 7;

    int r = 0;
    int c = 0;

    cout << "A: Move Left\n";
    cout << "D: Move Right\n";
    cout << "S: Move Down\n";
    cout << "Q: Quit\n";

    while (display(img, 60))
    {

        if (score >= 1000)
        {
    fall_delay = 0.2;
        }

        fall_timer += GetFrameTime();

        if (is_key_pressed(' '))
        {
            rotate_block();
        }

        if (fall_timer >= fall_delay)
        {
            if (can_place(block_x, block_y + 1))
            {
                block_y++;
            }
            else
            {
                block_stopped = true;
            }

            fall_timer = 0;
        }

        draw_board();
        draw_block();

        draw_label(img, 180, 45, DARKGRAY,
                   TextFormat("SCORE: %d", score),
                   10, 8, 22, WHITE, 720, 40, r, c);

          draw_label(img, 180, 45, DARKGRAY,
                   TextFormat("<-- A"),
                   10, 8, 22, BLACK, 720, 90, r, c);  
           draw_label(img, 180, 45, DARKGRAY,
                   TextFormat("D -->"),
                   10, 8, 22, BLACK, 790, 90, r, c);     
                   
            draw_label(img, 180, 45, DARKGRAY,
           "S: V",
           10, 8, 22, BLACK, 790, 140, r, c);       

        if (is_key_pressed('Q'))
        {
            close_display();
        }

        if (is_key_pressed('D'))
        {
            if (can_place(block_x + 1, block_y))
            {
                block_x++;
            }
        }

        if (is_key_pressed('A'))
        {
            if (can_place(block_x - 1, block_y))
            {
                block_x--;
            }
        }

        if (is_key_pressed('S'))
        {
            if (can_place(block_x, block_y + 1))
            {
                block_y++;
            }
        }

        if (block_stopped == true)
        {
            int i = 0;

            while (i < 4)
            {
                int row = block_y + shapes[selected_block][i][0];
                int col = block_x + shapes[selected_block][i][1];

                board[row][col] = 1;

                i++;
            }

            clear_rows();

            selected_block = rand() % 7;

            block_x = 6;
            block_y = 0;

            block_stopped = false;

            if (!can_place(block_x, block_y))
            {
                cout << "GAME OVER!" << endl;
                close_display();
            }
        }
    }

    close_display();

    return 0;
}

/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
