#include "Tetromino.h"
#include"Figures.h"
#include <cstdlib>

Tetromino::Tetromino()
{
    generate();
}

void Tetromino::generate()
{
    type = rand() % 7;
    color = 1 + rand() % 7;

    for (int i = 0; i < 4; i++)
    {
        blocks[i].x = figures[type][i] % 2 + 4;
        blocks[i].y = figures[type][i] / 2;
    }
}

void Tetromino::rotate()
{
    if (type == 6)
        return;

    Point p = blocks[1];

    for (int i = 0; i < 4; i++)
    {
        int x = blocks[i].y - p.y;
        int y = blocks[i].x - p.x;

        blocks[i].x = p.x - x;
        blocks[i].y = p.y + y;
    }


}

void Tetromino::move(int dx)
{
    for (int i = 0; i < 4; i++)
    {
        blocks[i].x += dx;
    }
}
