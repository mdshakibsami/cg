#include <iostream>
#include <algorithm>
#include <cmath>
#include <graphics.h>
using namespace std;

void scanLineFill(int x[], int y[], int n, int col) {
    int ymin = y[0], ymax = y[0];
    for (int i = 1; i < n; i++) {
        ymin = min(ymin, y[i]);
        ymax = max(ymax, y[i]);
    }

    setcolor(col);
    for (int sy = ymin; sy < ymax; sy++) {
        int nodes[50], cnt = 0;

        for (int i = 0; i < n; i++) {
            int j = (i + 1) % n;
            if (y[i] == y[j]) continue;

            if (sy >= min(y[i], y[j]) && sy < max(y[i], y[j])) {
                double ix = x[i] + (double)(sy - y[i]) * (x[j] - x[i]) / (y[j] - y[i]);
                nodes[cnt++] = (int)round(ix);
            }
        }

        sort(nodes, nodes + cnt);
        for (int i = 0; i + 1 < cnt; i += 2) {
            line(nodes[i], sy, nodes[i + 1], sy);
        }
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    int x[] = {200, 100, 300};
    int y[] = {80,  240, 240};

    scanLineFill(x, y, 3, YELLOW);

    getch();
    closegraph();
    return 0;
}