#include <iostream>
#include <cmath>
#include <cstdio>
#include <graphics.h>
using namespace std;

const double PI = 3.14159265;
const int OX = 240, OY = 240;

void axes(int cx, int cy, double deg, int color) {
    double r = deg * PI / 180.0;
    int dx = (int)round(140 * cos(r));
    int dy = (int)round(140 * sin(r));
    setcolor(color);
    line(cx - dx, cy + dy, cx + dx, cy - dy);
    line(cx + dy, cy + dx, cx - dy, cy - dx);
}

int main() {
    int x = 120, y = 80, tx = 20, ty = 10;
    double deg = 30.0, sx = 2.0, sy = 2.0;
    double r = deg * PI / 180.0;
    char msg[120];

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

  
    cleardevice();
    axes(OX, OY, 0, WHITE);
    axes(OX + tx, OY - ty, 0, GREEN);
    setcolor(YELLOW); line(OX, OY, OX + x, OY - y);
    sprintf(msg, "Translate -> New Coord: (%d, %d)", x - tx, y - ty);
    outtextxy(15, 15, msg);
    getch();

   
    cleardevice();
    axes(OX, OY, 0, WHITE);
    axes(OX, OY, deg, LIGHTCYAN);
    setcolor(YELLOW); line(OX, OY, OX + x, OY - y);
    sprintf(msg, "Rotate -> New Coord: (%d, %d)",
            (int)round(x * cos(r) + y * sin(r)),
            (int)round(-x * sin(r) + y * cos(r)));
    outtextxy(15, 15, msg);
    getch();

    
    cleardevice();
    axes(OX, OY, 0, WHITE);
    setcolor(YELLOW); line(OX, OY, OX + x, OY - y);
    sprintf(msg, "Scale -> New Coord: (%d, %d)",
            (int)round(x / sx), (int)round(y / sy));
    outtextxy(15, 15, msg);
    getch();

    closegraph();
    return 0;
}