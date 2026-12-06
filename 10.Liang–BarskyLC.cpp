#include <iostream>
#include <cmath>
#include <algorithm>
#include <graphics.h>
using namespace std;

const int xmin = 100, ymin = 100, xmax = 300, ymax = 250;

void liangBarskyClip(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1, dy = y2 - y1;
    int p[4] = {-dx, dx, -dy, dy};
    int q[4] = {x1 - xmin, xmax - x1, y1 - ymin, ymax - y1};
    double u1 = 0.0, u2 = 1.0;

    for (int i = 0; i < 4; i++) {
        if (p[i] == 0 && q[i] < 0) return;
        if (p[i] < 0) u1 = max(u1, (double)q[i] / p[i]);
        else if (p[i] > 0) u2 = min(u2, (double)q[i] / p[i]);
    }

    if (u1 <= u2) {
        setcolor(YELLOW);
        line((int)round(x1 + u1 * dx), (int)round(y1 + u1 * dy),
             (int)round(x1 + u2 * dx), (int)round(y1 + u2 * dy));
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    rectangle(xmin, ymin, xmax, ymax);
    setcolor(DARKGRAY);
    line(40, 120, 360, 220);
    liangBarskyClip(40, 120, 360, 220);
    getch();
    closegraph();
    return 0;
}