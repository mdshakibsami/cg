#include <iostream>
#include <algorithm>
#include <graphics.h>
using namespace std;

const int W = 800, H = 600;
double zbuf[H][W];

void drawRectZ(int x1, int y1, int x2, int y2, double z, int col) {
    for (int y = max(0, y1); y <= min(H - 1, y2); y++) {
        for (int x = max(0, x1); x <= min(W - 1, x2); x++) {
            if (z < zbuf[y][x]) {
                zbuf[y][x] = z;
                putpixel(x, y, col);
            }
        }
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    fill(&zbuf[0][0], &zbuf[0][0] + H * W, 1e9);

    drawRectZ(120, 100, 260, 220, 8.0, LIGHTCYAN); // দূরের তল (z = 8)
    drawRectZ(180, 150, 320, 270, 3.0, YELLOW);    // কাছের তল (z = 3, সামনে থাকবে)

    getch();
    closegraph();
    return 0;
}