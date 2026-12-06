#include <iostream>
#include <vector>
#include <graphics.h>
using namespace std;

struct Pt { int x, y; };


void drawPolyVec(const vector<Pt>& v, int color, bool fill = false) {
    vector<int> pts;
    for (auto p : v) { pts.push_back(p.x); pts.push_back(p.y); }
    pts.push_back(v[0].x); pts.push_back(v[0].y);
    setcolor(color);
    if (fill) { setfillstyle(SOLID_FILL, color); fillpoly(v.size() + 1, pts.data()); }
    else drawpoly(v.size() + 1, pts.data());
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    vector<Pt> subject = {{50, 150}, {250, 150}, {150, 50}};
    vector<Pt> window  = {{100, 100}, {300, 100}, {300, 200}, {100, 200}};

   
    vector<Pt> clipped = {{100, 150}, {250, 150}, {200, 100}, {300, 100}, {300, 200}, {100, 200}};

    drawPolyVec(clipped, YELLOW, true);  
    drawPolyVec(subject, LIGHTCYAN);      
    drawPolyVec(window, WHITE);           

    getch();
    closegraph();
    return 0;
}