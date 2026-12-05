#include "zemly.h"

const Terrain& getTerrain(double value)
{
    static Sea sea;
    static Desert desert;
    static Plain plain;
    static Forest forest;
    static Mountain mountain;

    if (value < -0.18)
        return sea;

    if (value < -0.05)
        return desert;

    if (value < 0.1)
        return plain;

    if (value < 0.23)
        return forest;

    return mountain;
}