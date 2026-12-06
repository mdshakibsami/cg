#include <iostream>
#include <cmath>
#include <graphics.h>
using namespace std;

const double PI = 3.14159265;

void translateLine(int x1, int y1, int x2, int y2, int tx, int ty) {
    setcolor(RED);
    line(x1 + tx, y1 + ty, x2 + tx, y2 + ty);
}

void rotateLine(int x1, int y1, int x2, int y2, double deg) {
    double r = deg * PI / 180.0;
    int rx1 = (int)round(x1 * cos(r) - y1 * sin(r));
    int ry1 = (int)round(x1 * sin(r) + y1 * cos(r));
    int rx2 = (int)round(x2 * cos(r) - y2 * sin(r));
    int ry2 = (int)round(x2 * sin(r) + y2 * cos(r));
    setcolor(YELLOW);
    line(rx1, ry1, rx2, ry2);
}

void scaleLine(int x1, int y1, int x2, int y2, double sx, double sy) {
    setcolor(LIGHTCYAN);
    line((int)round(x1 * sx), (int)round(y1 * sy), (int)round(x2 * sx), (int)round(y2 * sy));
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    int x1 = 50, y1 = 100, x2 = 150, y2 = 100;
    setcolor(WHITE);
    line(x1,y1,x2,y2);

    translateLine(x1, y1, x2, y2, 10, 40);
    rotateLine(x1, y1, x2, y2, 30);
    scaleLine(x1, y1, x2, y2, 1.5, 1.5);
    getch();
    closegraph();
    return 0;
}