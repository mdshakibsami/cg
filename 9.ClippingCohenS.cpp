#include <iostream>
#include <graphics.h>
using namespace std;

const int XMIN = 100, YMIN = 100, XMAX = 300, YMAX = 250;
const int INSIDE = 0, LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8;

int getCode(int x, int y) {
    int code = INSIDE;
    if (x < XMIN) code |= LEFT;
    else if (x > XMAX) code |= RIGHT;
    if (y < YMIN) code |= BOTTOM;
    else if (y > YMAX) code |= TOP;
    return code;
}

void clipLine(int x1, int y1, int x2, int y2) {
    int c1 = getCode(x1, y1), c2 = getCode(x2, y2);

    while (true) {
        if ((c1 | c2) == 0) {         
            setcolor(YELLOW);
            line(x1, y1, x2, y2);
            break;
        }
        if (c1 & c2) break;            

        int out = c1 ? c1 : c2;
        double x = 0, y = 0;

        if (out & TOP) {
            x = x1 + (double)(x2 - x1) * (YMAX - y1) / (y2 - y1);
            y = YMAX;
        } else if (out & BOTTOM) {
            x = x1 + (double)(x2 - x1) * (YMIN - y1) / (y2 - y1);
            y = YMIN;
        } else if (out & RIGHT) {
            y = y1 + (double)(y2 - y1) * (XMAX - x1) / (x2 - x1);
            x = XMAX;
        } else {                        // LEFT
            y = y1 + (double)(y2 - y1) * (XMIN - x1) / (x2 - x1);
            x = XMIN;
        }

        if (out == c1) {
            x1 = (int)x; y1 = (int)y;
            c1 = getCode(x1, y1);
        } else {
            x2 = (int)x; y2 = (int)y;
            c2 = getCode(x2, y2);
        }
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    setcolor(WHITE);
    rectangle(XMIN, YMIN, XMAX, YMAX);

    setcolor(DARKGRAY);
    line(50, 120, 360, 220);

    clipLine(50, 120, 360, 220);

    getch();
    closegraph();
    return 0;
}