#include <iostream>
#include <cmath>
#include <cstdio>
#include <graphics.h>
using namespace std;

void drawRect(int x[], int y[], int color) {
    setcolor(color);
    for (int i = 0; i < 4; i++) {
        int j = (i + 1) % 4;
        line(x[i], y[i], x[j], y[j]);
    }
}

void shearShape(int ox[], int oy[], int nx[], int ny[], double shx, double shy) {
    for (int i = 0; i < 4; i++) {
        nx[i] = (int)round(ox[i] + shx * oy[i]);
        ny[i] = (int)round(oy[i] + shy * ox[i]);
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    int ox[4] = {120, 220, 220, 120};
    int oy[4] = {140, 140, 220, 220};
    int sx[4], sy[4];

    // 1. Original
    cleardevice();
    drawRect(ox, oy, YELLOW);
    getch();

    // 2. X-axis Shear
    cleardevice();
    shearShape(ox, oy, sx, sy, 0.5, 0.0);
    drawRect(ox, oy, DARKGRAY);
    drawRect(sx, sy, GREEN);
    getch();

    // 3. Y-axis Shear
    cleardevice();
    shearShape(ox, oy, sx, sy, 0.0, 0.4);
    drawRect(ox, oy, DARKGRAY);
    drawRect(sx, sy, LIGHTCYAN);
    getch();

    // 4. Combined X-Y Shear
    cleardevice();
    shearShape(ox, oy, sx, sy, 0.5, 0.4);
    drawRect(ox, oy, DARKGRAY);
    drawRect(sx, sy, LIGHTMAGENTA);
    getch();

    closegraph();
    return 0;
}