#include <iostream>
#include <cmath>
#include <graphics.h>
using namespace std;

const double PI = 3.14159265;

void draw8Way(int xc, int yc, int x, int y, int color) {
    putpixel(xc + x, yc + y, color); putpixel(xc - x, yc + y, color);
    putpixel(xc + x, yc - y, color); putpixel(xc - x, yc - y, color);
    putpixel(xc + y, yc + x, color); putpixel(xc - y, yc + x, color);
    putpixel(xc + y, yc - x, color); putpixel(xc - y, yc - x, color);
}

void polynomialCircle(int xc, int yc, int r) {
    for (int x = 0; x <= r; x++) {
        int y = (int)round(sqrt((double)(r * r - x * x)));
        draw8Way(xc, yc, x, y, YELLOW);
    }
}

void trigCircle(int xc, int yc, int r) {
    for (double deg = 0; deg <= 45; deg += 0.5) {
        double rad = deg * PI / 180.0;
        int x = (int)round(r * cos(rad));
        int y = (int)round(r * sin(rad));
        draw8Way(xc, yc, x, y, LIGHTCYAN);
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    polynomialCircle(200, 200, 70);
    trigCircle(380, 200, 70);
    getch();
    closegraph();
    return 0;
}