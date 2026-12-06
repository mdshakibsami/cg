#include <iostream>
#include <graphics.h>
using namespace std;

void draw8Way(int xc, int yc, int x, int y) {
    putpixel(xc + x, yc + y, YELLOW); putpixel(xc - x, yc + y, YELLOW);
    putpixel(xc + x, yc - y, YELLOW); putpixel(xc - x, yc - y, YELLOW);
    putpixel(xc + y, yc + x, YELLOW); putpixel(xc - y, yc + x, YELLOW);
    putpixel(xc + y, yc - x, YELLOW); putpixel(xc - y, yc - x, YELLOW);
}

void midpointCircle(int xc, int yc, int r) {
    int x = 0, y = r;
    int p = 1-r;
    
    while (x<=y)
    {
        draw8Way(xc,yc,x,y);
        x++;
        if(p<0) p+= 2*x+1;
        else{
            y--;
            p+= 2*x+1-2*y;
        }
    }
    
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    midpointCircle(250, 200, 80);
    getch();
    closegraph();
    return 0;
}