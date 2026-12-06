#include <iostream>
#include <vector>
#include <cmath>
#include <graphics.h>
using namespace std;

double basis(int i, int k, double u, const vector<double>& U, double uMax) {
    if (k == 1) {
        if (fabs(u - uMax) < 1e-9 && u >= U[i] && u <= U[i + 1]) return 1.0;
        return (u >= U[i] && u < U[i + 1]) ? 1.0 : 0.0;
    }
    double d1 = U[i + k - 1] - U[i];
    double d2 = U[i + k] - U[i + 1];
    double c1 = (d1 != 0) ? ((u - U[i]) / d1) * basis(i, k - 1, u, U, uMax) : 0.0;
    double c2 = (d2 != 0) ? ((U[i + k] - u) / d2) * basis(i + 1, k - 1, u, U, uMax) : 0.0;
    return c1 + c2;
}

vector<double> makeClampedKnots(int n, int k) {
   
    vector<double> U(n + k + 1, 0.0);
    int midCount = (n + 1) - k; 
    double val = 1.0;

    for (int i = k; i < k + midCount; i++) {
        U[i] = val++;
    }
    for (int i = k + midCount; i <= n + k; i++) {
        U[i] = val;
    }
    return U;
}

void drawBSpline(const vector<int>& x, const vector<int>& y, int k) {
    int n = (int)x.size() - 1;
    vector<double> U = makeClampedKnots(n, k);

    double uMin = U[k - 1];
    double uMax = U[n + 1];

    for (double u = uMin; u <= uMax; u += 0.002) {
        double px = 0.0, py = 0.0;
        for (int i = 0; i <= n; i++) {
            double b = basis(i, k, u, U, uMax);
            px += b * x[i];
            py += b * y[i];
        }
        putpixel((int)round(px), (int)round(py), YELLOW);
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    vector<int> x = {80, 150, 260, 350, 430};
    vector<int> y = {280, 100, 300, 110, 260};

   
    setcolor(DARKGRAY);
    for (size_t i = 0; i + 1 < x.size(); i++) {
        line(x[i], y[i], x[i + 1], y[i + 1]);
    }
    setcolor(LIGHTCYAN);
    for (size_t i = 0; i < x.size(); i++) {
        circle(x[i], y[i], 4);
    }

    drawBSpline(x, y, 4); 
    getch();
    closegraph();
    return 0;
}