#include "perlin.h"
#include <cstdlib>

Perlin::Perlin(int width, int height)
{
    grid.resize(height, vector<int>(width));

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            grid[y][x] = rand() % 4;
        }
    }
}

double Perlin::gradient(int x, int y, double dx, double dy)
{
    int direction = grid[y][x];

    if (direction == 0)
        return dx;

    if (direction == 1)
        return -dx;

    if (direction == 2)
        return dy;

    return -dy;
}

double Perlin::mix(double a, double b, double t)
{
    t = t * t * (3 - 2 * t);

    return a + (b - a) * t;
}

double Perlin::noise(double x, double y)
{
    int i = int(x);
    int j = int(y);

    double dx = x - i;
    double dy = y - j;

    double a = gradient(i, j, dx, dy);
    double b = gradient(i + 1, j, dx - 1, dy);
    double c = gradient(i, j + 1, dx, dy - 1);
    double d = gradient(i + 1, j + 1, dx - 1, dy - 1);

    double top = mix(a, b, dx);
    double bottom = mix(c, d, dx);

    return mix(top, bottom, dy);
}