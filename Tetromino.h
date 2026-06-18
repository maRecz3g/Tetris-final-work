#pragma once

#include "Point.h"

class Tetromino
{
public:
    Point blocks[4];
    Point oldBlocks[4];

    int type;
    int color;

    Tetromino();

    void generate();

    void rotate();

    void move(int dx);

};