#include <iostream>
#include <cstdlib>
#include <ctime>
#include "perlin.h"
#include "zemly.h"

using namespace std;

int main()
{
    srand(time(0));

    int width, height;

    cout << "Введите ширину и высоту: ";
    cin >> width >> height;

    if (!cin || width <= 0 || height <= 0)
    {
        cout << "Ошибка размера\n";
        return 1;
    }

    Perlin perlin(width / 5 + 2, height / 5 + 2);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            double value = perlin.noise(x / 5.0, y / 5.0);

            cout << getTerrain(value).symbol();
        }

        cout << '\n';
    }

    return 0;
}