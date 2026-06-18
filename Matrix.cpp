#include "Matrix.h"

Matrix::Matrix()
{
    score = 0;

    for (int i = 0; i < M; i++)
    {
        for (int j = 0; j < N; j++)
        {
            field[i][j] = 0;
        }
    }
}

void Matrix::addScore(int points)
{
    score += points;
}

