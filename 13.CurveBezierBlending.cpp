#include <iostream>
#include <cmath>
#include <graphics.h>
using namespace std;

void drawBezierCurve(int x[4], int y[4]) {
    for (double t = 0.0; t <= 1.0; t += 0.001) {
        double b0 = pow(1 - t, 3);
        double b1 = 3 * t * pow(1 - t, 2);
        double b2 = 3 * pow(t, 2) * (1 - t);
        double b3 = pow(t, 3);

        int px = (int)round(b0 * x[0] + b1 * x[1] + b2 * x[2] + b3 * x[3]);
        int py = (int)round(b0 * y[0] + b1 * y[1] + b2 * y[2] + b3 * y[3]);
        putpixel(px, py, YELLOW);
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    int x[4] = {100, 150, 300, 350};
    int y[4] = {300, 100, 100, 300};

    setcolor(LIGHTCYAN);
    for (int i = 0; i < 4; i++) circle(x[i], y[i], 4);

    drawBezierCurve(x, y);
    getch();
    closegraph();
    return 0;
}