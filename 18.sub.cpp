#include <iostream>
#include <vector>
#include <cmath>
#include <graphics.h>
using namespace std;

struct Pt { double x, y; };

vector<Pt> subdivide(const vector<Pt>& pts) {
    vector<Pt> next;
    for (size_t i = 0; i + 1 < pts.size(); i++) {
        Pt q = {0.75 * pts[i].x + 0.25 * pts[i + 1].x,
                0.75 * pts[i].y + 0.25 * pts[i + 1].y};
        Pt r = {0.25 * pts[i].x + 0.75 * pts[i + 1].x,
                0.25 * pts[i].y + 0.75 * pts[i + 1].y};
        next.push_back(q);
        next.push_back(r);
    }
    return next;
}

void drawPolyline(const vector<Pt>& pts, int col) {
    setcolor(col);
    for (size_t i = 0; i + 1 < pts.size(); i++) {
        line((int)round(pts[i].x), (int)round(pts[i].y),
             (int)round(pts[i + 1].x), (int)round(pts[i + 1].y));
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    vector<Pt> pts = {{100, 300}, {220, 80}, {360, 80}, {480, 300}};
    drawPolyline(pts, DARKGRAY); 

    for (int step = 0; step < 4; step++) pts = subdivide(pts);
    drawPolyline(pts, YELLOW);   

    getch();
    closegraph();
    return 0;
}