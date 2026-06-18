#pragma once

class Matrix
{
public:

    static const int M = 20;
    static const int N = 10;

    int field[M][N];

    int score;
    Matrix();
    void addScore(int points);
    

};