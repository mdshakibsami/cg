#include <iostream>
#include <cmath>
#include <graphics.h>
using namespace std;

void drawUShapeSurface(int ox, int oy) {
    for (double y = 0; y <= 100; y += 10) {
        for (double x = -7; x <= 7; x += 0.05) {
            double z = x * x * 3.5;   

            int sx = (int)round(ox + x * 12 + 0.4 * y);
            int sy = (int)round(oy - z - 0.4 * y);
            putpixel(sx, sy, YELLOW);
        }
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    drawUShapeSurface(260, 320);
    getch();
    closegraph();
    return 0;
}