#pragma once
#include <vector>

using namespace std;

class Perlin
{
private:
    vector<vector<int>> grid;

    double gradient(int x, int y, double dx, double dy);
    double mix(double a, double b, double t);

public:
    Perlin(int width, int height);
    double noise(double x, double y);
};