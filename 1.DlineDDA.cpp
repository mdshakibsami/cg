#include<bits/stdc++.h>
#include<graphics.h>
using namespace std;

void directLine(int x1, int y1, int x2, int y2)
{
    float m = (float)(y2-y1) / (float)(x2-x1);
    float c = y1 - m*x1;
    for(int x=x1;x<=x2;x++) putpixel(x,(int)round(m*x+c), GREEN);
    
}

void DDA(int x1,int y1, int x2, int y2)
{
    int steps = max(abs(x2-x1),abs(y2-y1));
    float dx = (float)(x2-x1)/steps, dy = float(y2-y1)/steps;

    float x = x1, y = y1;

    for(int i=0;i<=steps;i++, x+=dx, y+=dy) putpixel((int)round(x), (int)round(y),RED);
}

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd,&gm,(char*)"");

    directLine(100, 120, 350, 120);
    DDA(100, 200, 500, 450);

    getch();
    closegraph();
    return 0;
}