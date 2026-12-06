#include <iostream>
#include <vector>
#include <graphics.h>
using namespace std;

struct Pt { double x, y; };
const double xmin = 100, ymin = 100, xmax = 300, ymax = 250;

bool inside(Pt p, int edge) {
    if (edge == 0) return p.x >= xmin; // Left
    if (edge == 1) return p.x <= xmax; // Right
    if (edge == 2) return p.y >= ymin; // Bottom
    return p.y <= ymax;                // Top
}

Pt intersect(Pt a, Pt b, int edge) {
    double m = (b.x != a.x) ? (b.y - a.y) / (b.x - a.x) : 0;
    if (edge == 0) return {xmin, a.y + m * (xmin - a.x)};
    if (edge == 1) return {xmax, a.y + m * (xmax - a.x)};
    if (edge == 2) return {(b.x != a.x) ? a.x + (ymin - a.y) / m : a.x, ymin};
    return {(b.x != a.x) ? a.x + (ymax - a.y) / m : a.x, ymax};
}

vector<Pt> clipPoly(vector<Pt> poly) {
    for (int edge = 0; edge < 4; edge++) {
        vector<Pt> out;
        for (size_t i = 0; i < poly.size(); i++) {
            Pt s = poly[i], p = poly[(i + 1) % poly.size()];
            if (inside(s, edge) && inside(p, edge)) out.push_back(p);
            else if (inside(s, edge) && !inside(p, edge)) out.push_back(intersect(s, p, edge));
            else if (!inside(s, edge) && inside(p, edge)) {
                out.push_back(intersect(s, p, edge));
                out.push_back(p);
            }
        }
        poly = out;
    }
    return poly;
}

void drawPoly(const vector<Pt>& v, int col) {
    vector<int> pts;
    for (auto p : v) { pts.push_back((int)p.x); pts.push_back((int)p.y); }
    pts.push_back((int)v[0].x); pts.push_back((int)v[0].y);
    setcolor(col);
    drawpoly(v.size() + 1, pts.data());
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    rectangle(xmin, ymin, xmax, ymax);
    vector<Pt> poly = {{50, 160}, {220, 70}, {340, 200}, {180, 290}};
    drawPoly(poly, DARKGRAY);
    drawPoly(clipPoly(poly), YELLOW);
    getch();
    closegraph();
    return 0;
}