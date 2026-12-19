
// Hajrah Naveed
// bscs26092
#include "picture.h"
#include "helper.h"
#include "raylib.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
Picture oldImg;
Picture newImg;
void grey(Picture& img)
{
 int y=0;
 while(y<img.H)
 {
    int x=0;
    while(x<img.W)
    {
        int average=(img.pic[y][x][0]+img.pic[y][x][1]+img.pic[y][x][2])/3;
        img.pic[y][x][0]=average;
        img.pic[y][x][1]=average;
        img.pic[y][x][2]=average;
        x++;
    }
    y++;
 }
}

void red(Picture& img)
{
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            img.pic[y][x][0]=255;
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;

            x++;
        }

        y++;
    }
}
void white(Picture& img)
{
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            img.pic[y][x][0]=255;
            img.pic[y][x][1] = 255;
            img.pic[y][x][2] = 255;

            x++;
        }

        y++;
    }
}
void tint(Picture& img,int r,int g,int b)
{
    int y=0;
    while(y<img.H)
    {
        int x=0;
        while(x<img.W)
        {
            int newred = img.pic[y][x][0]+r;
            int newgreen=img.pic[y][x][1]+g;
            int newblue= img.pic[y][x][2]+b;
             if (newred > 255)
                newred = 255;

            if (newgreen > 255)
                newgreen = 255;

            if (newblue > 255)
                newblue = 255;

            if (newred < 0)
                newred = 0;

            if (newgreen < 0)
                newgreen = 0;

            if (newblue < 0)
                newblue = 0;

            img.pic[y][x][0] = newred;
            img.pic[y][x][1] = newgreen;
            img.pic[y][x][2] = newblue;
            x++;
        }
        y++;
    }
}

void frame(Picture& img,int thickness,int r,int g,int b)
{
    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W)
        {
            if (x < thickness || x >= img.W - thickness ||
                y < thickness || y >= img.H - thickness)
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
       y++;
    }
}
void border(Picture& img, int r, int g, int b)
{
    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W)
        {
            if (x < 10 || x >= img.W - 10 ||
                y < 10 || y >= img.H - 10)
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}
int shape(Picture& img,int tool)
{
    if(tool==1)
    return 1;
    else if(tool==2)
    return 2;
    else if(tool==3)
    return 3;
    else if(tool==4)
    return 4;
    else if(tool==5)
    return 5;
    else if (tool==6)
    return 6;
    else
     return 0;
}
int readNumber()
{
    int number;
    cin >> number;
    return number;
}

void rectangle(Picture& img, int W1, int H1, int width,int height, int r, int g, int b)
{
    int W2 = W1 + width;
    int H2 = H1 + height;

    int y = H1;
    while (y < H2)
    {
        int x = W1;
        while (x < W2)
        {
            if (x >= 0 && x < img.W &&
                y >= 0 && y < img.H)
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}
void circle(Picture& img, int cx, int cy, int radius,
            int r, int g, int b)
{
    int y = cy - radius;
    while (y <= cy + radius)
    {
        int x = cx - radius;
        while (x <= cx + radius)
        {
            int dx = x - cx;
            int dy = y - cy;
            if (dx * dx + dy * dy <= radius * radius &&
                x >= 0 && x < img.W &&
                y >= 0 && y < img.H)
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
              x++;
        }
        y++;
    }
}
void line(Picture& img,int length,int W1,int H1,char direc,int r,int g,int b)
{
    int y=H1;
    int x=W1;
   if(direc=='H')
   {
    int i=0;
    while ( i < length)
    {
        if (x + i >= 0 && x + i < img.W &&
            y >= 0 && y < img.H)
        {
            img.pic[y][x + i][0] = r;
            img.pic[y][x + i][1] = g;
            img.pic[y][x + i][2] = b;
        }
        i++;
    }
   }
   if(direc=='V')
   {
    int i=0;
 while ( i < length)
    {
        if (x >= 0 && x < img.W &&
            y + i >= 0 && y + i < img.H)
        {
            img.pic[y + i][x][0] = r;
            img.pic[y + i][x][1] = g;
            img.pic[y + i][x][2] = b;
        }
        i++;
    }
   }
   
}

void triangle(Picture& img, int x, int y, int size,
              int r, int g, int b)
{
    int row = 0;

    while (row < size)
    {
        int col = 0;

        while (col <= row)
        {
            int px = x + col - row / 2;
            int py = y + row;

            if (px >= 0 && px < img.W &&
                py >= 0 && py < img.H)
            {
                img.pic[py][px][0] = r;
                img.pic[py][px][1] = g;
                img.pic[py][px][2] = b;
            }

            col++;
        }

        row++;
    }
}

void arc(Picture& img, int cx, int cy, int radius,
         int r, int g, int b)
{
    int y = 0;

    while (y <= radius)
    {
        int x = -radius;

        while (x <= radius)
        {
            if (x * x + y * y <= radius * radius &&
                x * x + y * y >= (radius - 2) * (radius - 2))
            {
                int px = cx + x;
                int py = cy - y;

                if (px >= 0 && px < img.W &&
                    py >= 0 && py < img.H)
                {
                    img.pic[py][px][0] = r;
                    img.pic[py][px][1] = g;
                    img.pic[py][px][2] = b;
                }
            }
            x++;
        }
        y++;
    }
}
void mirror(Picture& img)
{
    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W / 2)
        {
            int tempR = img.pic[y][x][0];
            int tempG = img.pic[y][x][1];
            int tempB = img.pic[y][x][2];

            img.pic[y][x][0] = img.pic[y][img.W - 1 - x][0];
            img.pic[y][x][1] = img.pic[y][img.W - 1 - x][1];
            img.pic[y][x][2] = img.pic[y][img.W - 1 - x][2];

            img.pic[y][img.W - 1 - x][0] = tempR;
            img.pic[y][img.W - 1 - x][1] = tempG;
            img.pic[y][img.W - 1 - x][2] = tempB;
            x++;
        }
        y++;
    }
}
Picture new1;
void stretch(Picture& img, int percentage)
{
   new1=img;
    int oldW = img.W;
    int oldH = img.H;

    int newW = oldW * (100 + percentage) / 100;
    int newH = oldH * (100 + percentage) / 100;

    if (newW <= 0 || newH <= 0 || newW > 1000 || newH > 1000)
        return;

    int y = 0;
    while (y < newH)
    {
        int x = 0;
        while (x < newW)
        {
            int oldX = x * oldW / newW;
            int oldY = y * oldH / newH;

            img.pic[y][x][0] = new1.pic[oldY][oldX][0];
            img.pic[y][x][1] = new1.pic[oldY][oldX][1];
            img.pic[y][x][2] = new1.pic[oldY][oldX][2];

            x++;
        }
        y++;
    }

    img.W = newW;
    img.H = newH;
}
void crop(Picture& img, int percentage)
{
    int cutX = img.W * percentage / 100;
    int cutY = img.H * percentage / 100;

     new1 = img;

    int y = 0;
    while (y < img.H - 2 * cutY)
    {
        int x = 0;
        while (x < img.W - 2 * cutX)
        {
            img.pic[y][x][0] = new1.pic[y + cutY][x + cutX][0];
            img.pic[y][x][1] = new1.pic[y + cutY][x + cutX][1];
            img.pic[y][x][2] = new1.pic[y + cutY][x + cutX][2];
            x++;
        }
        y++;
    }

    img.W = img.W - 2 * cutX;
    img.H = img.H - 2 * cutY;
}
void text(int x, int y)
{
    char message[100];

    cout << "Enter your text: ";
    cin.ignore();
    cin.getline(message, 100);

    DrawText(message, x, y, 20, BLACK);
}
int main()
{
    img.W = 400;
    img.H = 300;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 225;
            img.pic[y][x][1] = 225;
            img.pic[y][x][2] = 225;
            x++;
        }
        y++;
    }

int tool1 = 1;  
int tool=0;
int r = 0;
int g = 0;
int b = 0;
int startX=0, startY=0,endX=0,endY=0;
bool mousepress=true;
int radius=0;
int length=0;
char direc;
int percentage=0,percentage1=0;;
int thickness=0;
int width=0,height=0;
int textX = 0;
int textY = 0;
char message[100] = "";
bool showText = false;
    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";
    cout << "Press S for shapes"<< endl<<"Press Q to quit"<<endl<< "Press M for mirror"<<endl<<"Press O for border"<<endl<<"Press F for frame"<<endl<<"Press I for tint"<<endl<<"Press J for grey"<<endl<<"Press C for crop"<<endl<<"Press P for Stretch"<<endl<<"Press X for red canvas"<<endl<<"Press W for white canvas"<<endl;
    cout<<"Press ctrl+U  for bmp image"<<endl;
    cout<<"ctrl+Z for undo    ctrl+Y for redo    (only once)"<<endl;
    cout << "Press R for Red, G for Green, B for Blue, K for Black colour"<<endl ;
    while (display(img, 60)) 
    {
        DrawRectangle(10, 10, 80, 35, LIGHTGRAY);
        DrawText("UNDO", 25, 20, 20, BLACK);
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        if(is_key_pressed('S'))
        {
             cout<<"Press 1 for pencil, Press 2 for rectangle, Press 3 for circle, Press 4 for line, 5 for triangle, 6 for arcs"<<endl ;
             tool1=readNumber();
             tool=shape(img,tool1);
             if(tool==2)
             {
                cout<<"Enter width: ";
                cin>>width;
                cout<<"Enter height: ";
                cin>>height;
                 oldImg = img;
             }
            if(tool==3)
            {
                cout<<"Radius: ";
                cin>>radius;
            }
            if(tool==4)
            {
                cout<<"H for horizontal, V for verticle"<<endl;
                cin>>direc;
                cout<<"Length: ";
                cin>>length;
            }
            if(tool==6)
            {
                 cout<<"Radius: ";
                cin>>radius;
            }
        }
         if(is_key_pressed('M'))
              {oldImg = img;
              mirror(img);
              }
        if(is_key_pressed('P'))
        {oldImg = img;
            int percentage;
            cout << "Enter stretch percentage: ";
             cin >> percentage;
            stretch(img, percentage);
        }
        if(is_key_pressed('O'))
        {oldImg = img;
            border(img,r,g,b);
        }
        if(is_key_pressed('F'))
        {oldImg = img;
            cout<<"Enter thickness: ";
            cin>>thickness;
            frame(img,thickness,r,g,b);
        }
        if(is_key_pressed('C'))
    {oldImg = img;
           cout<<"Enter Percentage: ";
           cin>>percentage1;
             crop(img,percentage1);
    }
   if(is_key_pressed('T'))
{oldImg = img;
    Position pos = get_mouse_pos();

    textX = pos.x;
    textY = pos.y;

    cout << "Enter text: ";
    cin.ignore();
    cin.getline(message, 100);

    tool = 0;
    showText = true;
}
    if(is_key_pressed('I'))
    {oldImg = img;
        cout<<"Enter red tint: ";
        cin>>r ;
        cout<<endl;
        cout<<"Enter green tint: ";
        cin>>g;
        cout<<endl;
        cout<<"Enter blue tint: ";
        cin>>b;
        tint(img,r,g,b);
    }
if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_Z))
{
    newImg=img;
   img = oldImg;
}
if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_Y))
{
      oldImg=img;
      img=newImg;
}
if(IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_U))
{
    oldImg = img;
Image loaded = LoadImage("picture.bmp");

int y1 = 0;

while (y1 < loaded.height)
{
    int x = 0;
    while (x < loaded.width)
    {
        Color c = GetImageColor(loaded, x, y1);

        img.pic[y1][x][0] = c.r;
        img.pic[y1][x][1] = c.g;
        img.pic[y1][x][2] = c.b;

        x++;
    }
    y1++;
}
UnloadImage(loaded);
}
    if(is_key_pressed('J'))
    {oldImg = img;
        grey(img);
    }
    if(is_key_pressed('X'))
    {oldImg = img;
        red(img);
    }
    if(is_key_pressed('W'))
    {oldImg = img;
        white(img);
    }
        if (is_key_pressed('R')) {
            r = 255;
            g = 0;
            b = 0;
        }
        if (is_key_pressed('G')) {
            r = 0;
            g = 255;
            b = 0;
        }
        if (is_key_pressed('B')) {
            r = 0;
            g = 0;
            b = 255;
        }
        if (is_key_pressed('K')) {
            r = 0;
            g = 0;
            b = 0;
        }
        
     
        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (tool==1 && is_mouse_left_down()) {
            oldImg = img;
            Position pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = r;
                        img.pic[py][px][1] = g;
                        img.pic[py][px][2] = b;
                    }
                    dx++;
                }
                dy++;
            }
        }
        if(tool==2 && is_mouse_left_pressed())
        {oldImg = img;
            Position pos= get_mouse_pos();
            rectangle(img,pos.x,pos.y,width,height,r,g,b);
        }

        if(tool==3 && is_mouse_left_pressed()) 
        {oldImg = img;
            Position cir = get_mouse_pos();
            circle(img,cir.x,cir.y,radius,r,g,b);
        }
        if(tool==4 && is_mouse_left_pressed())
        {
          oldImg = img;
            Position li = get_mouse_pos();
           line(img,length,li.x,li.y,direc,r,g,b);
          
        }
        if(tool==5 && is_mouse_left_pressed())
        {oldImg = img;
            Position pos = get_mouse_pos();
            triangle(img, pos.x, pos.y, 100, r, g, b);
        }
        if(tool==6 && is_mouse_left_pressed())
        {oldImg = img;
             Position pos = get_mouse_pos();
             arc(img, pos.x, pos.y, radius, r, g, b);
        }
        if(showText)
{
    DrawText(message, textX, textY, 20, BLACK);
}
        
    }
    return 0;
 }



/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
=======
// Hajrah Naveed
// bscs26092
#include "picture.h"
#include "helper.h"
#include "raylib.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
void grey(Picture& img)
{
 int y=0;
 while(y<img.H)
 {
    int x=0;
    while(x<img.W)
    {
        int average=(img.pic[y][x][0]+img.pic[y][x][1]+img.pic[y][x][2])/3;
        img.pic[y][x][0]=average;
        img.pic[y][x][1]=average;
        img.pic[y][x][2]=average;
        x++;
    }
    y++;
 }
}

void red(Picture& img)
{
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            img.pic[y][x][0]=255;
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;

            x++;
        }

        y++;
    }
}
void white(Picture& img)
{
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            img.pic[y][x][0]=255;
            img.pic[y][x][1] = 255;
            img.pic[y][x][2] = 255;

            x++;
        }

        y++;
    }
}
void tint(Picture& img,int r,int g,int b)
{
    int y=0;
    while(y<img.H)
    {
        int x=0;
        while(x<img.W)
        {
            int newred = img.pic[y][x][0]+r;
            int newgreen=img.pic[y][x][1]+g;
            int newblue= img.pic[y][x][2]+b;
             if (newred > 255)
                newred = 255;

            if (newgreen > 255)
                newgreen = 255;

            if (newblue > 255)
                newblue = 255;

            if (newred < 0)
                newred = 0;

            if (newgreen < 0)
                newgreen = 0;

            if (newblue < 0)
                newblue = 0;

            img.pic[y][x][0] = newred;
            img.pic[y][x][1] = newgreen;
            img.pic[y][x][2] = newblue;
            x++;
        }
        y++;
    }
}

void frame(Picture& img,int thickness,int r,int g,int b)
{
    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W)
        {
            if (x < thickness || x >= img.W - thickness ||
                y < thickness || y >= img.H - thickness)
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
       y++;
    }
}
void border(Picture& img, int r, int g, int b)
{
    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W)
        {
            if (x < 10 || x >= img.W - 10 ||
                y < 10 || y >= img.H - 10)
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}
int shape(Picture& img,int tool)
{
    if(tool==1)
    return 1;
    else if(tool==2)
    return 2;
    else if(tool==3)
    return 3;
    else if(tool==4)
    return 4;
    else if(tool==5)
    return 5;
    else if (tool==6)
    return 6;
    else
     return 0;
}
int readNumber()
{
    int number;
    cin >> number;
    return number;
}

void rectangle(Picture& img, int W1, int H1, int width,int height, int r, int g, int b)
{
    int W2 = W1 + width;
    int H2 = H1 + height;

    int y = H1;
    while (y < H2)
    {
        int x = W1;
        while (x < W2)
        {
            if (x >= 0 && x < img.W &&
                y >= 0 && y < img.H)
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}
void circle(Picture& img, int cx, int cy, int radius,
            int r, int g, int b)
{
    int y = cy - radius;
    while (y <= cy + radius)
    {
        int x = cx - radius;
        while (x <= cx + radius)
        {
            int dx = x - cx;
            int dy = y - cy;
            if (dx * dx + dy * dy <= radius * radius &&
                x >= 0 && x < img.W &&
                y >= 0 && y < img.H)
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
              x++;
        }
        y++;
    }
}
void line(Picture& img,int length,int W1,int H1,char direc,int r,int g,int b)
{
    int y=H1;
    int x=W1;
   if(direc=='H')
   {
    int i=0;
    while ( i < length)
    {
        if (x + i >= 0 && x + i < img.W &&
            y >= 0 && y < img.H)
        {
            img.pic[y][x + i][0] = r;
            img.pic[y][x + i][1] = g;
            img.pic[y][x + i][2] = b;
        }
        i++;
    }
   }
   if(direc=='V')
   {
    int i=0;
 while ( i < length)
    {
        if (x >= 0 && x < img.W &&
            y + i >= 0 && y + i < img.H)
        {
            img.pic[y + i][x][0] = r;
            img.pic[y + i][x][1] = g;
            img.pic[y + i][x][2] = b;
        }
        i++;
    }
   }
   
}

void triangle(Picture& img, int x, int y, int size,
              int r, int g, int b)
{
    int row = 0;

    while (row < size)
    {
        int col = 0;

        while (col <= row)
        {
            int px = x + col - row / 2;
            int py = y + row;

            if (px >= 0 && px < img.W &&
                py >= 0 && py < img.H)
            {
                img.pic[py][px][0] = r;
                img.pic[py][px][1] = g;
                img.pic[py][px][2] = b;
            }

            col++;
        }

        row++;
    }
}

void arc(Picture& img, int cx, int cy, int radius,
         int r, int g, int b)
{
    int y = 0;

    while (y <= radius)
    {
        int x = -radius;

        while (x <= radius)
        {
            if (x * x + y * y <= radius * radius &&
                x * x + y * y >= (radius - 2) * (radius - 2))
            {
                int px = cx + x;
                int py = cy - y;

                if (px >= 0 && px < img.W &&
                    py >= 0 && py < img.H)
                {
                    img.pic[py][px][0] = r;
                    img.pic[py][px][1] = g;
                    img.pic[py][px][2] = b;
                }
            }
            x++;
        }
        y++;
    }
}
void mirror(Picture& img)
{
    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W / 2)
        {
            int tempR = img.pic[y][x][0];
            int tempG = img.pic[y][x][1];
            int tempB = img.pic[y][x][2];

            img.pic[y][x][0] = img.pic[y][img.W - 1 - x][0];
            img.pic[y][x][1] = img.pic[y][img.W - 1 - x][1];
            img.pic[y][x][2] = img.pic[y][img.W - 1 - x][2];

            img.pic[y][img.W - 1 - x][0] = tempR;
            img.pic[y][img.W - 1 - x][1] = tempG;
            img.pic[y][img.W - 1 - x][2] = tempB;
            x++;
        }
        y++;
    }
}
Picture new1;
void stretch(Picture& img, int percentage)
{
   new1=img;
    int oldW = img.W;
    int oldH = img.H;

    int newW = oldW * (100 + percentage) / 100;
    int newH = oldH * (100 + percentage) / 100;

    if (newW <= 0 || newH <= 0 || newW > 1000 || newH > 1000)
        return;

    int y = 0;
    while (y < newH)
    {
        int x = 0;
        while (x < newW)
        {
            int oldX = x * oldW / newW;
            int oldY = y * oldH / newH;

            img.pic[y][x][0] = new1.pic[oldY][oldX][0];
            img.pic[y][x][1] = new1.pic[oldY][oldX][1];
            img.pic[y][x][2] = new1.pic[oldY][oldX][2];

            x++;
        }
        y++;
    }

    img.W = newW;
    img.H = newH;
}
void crop(Picture& img, int percentage)
{
    int cutX = img.W * percentage / 100;
    int cutY = img.H * percentage / 100;

     new1 = img;

    int y = 0;
    while (y < img.H - 2 * cutY)
    {
        int x = 0;
        while (x < img.W - 2 * cutX)
        {
            img.pic[y][x][0] = new1.pic[y + cutY][x + cutX][0];
            img.pic[y][x][1] = new1.pic[y + cutY][x + cutX][1];
            img.pic[y][x][2] = new1.pic[y + cutY][x + cutX][2];
            x++;
        }
        y++;
    }

    img.W = img.W - 2 * cutX;
    img.H = img.H - 2 * cutY;
}
void text(int x, int y)
{
    char message[100];

    cout << "Enter your text: ";
    cin.ignore();
    cin.getline(message, 100);

    DrawText(message, x, y, 20, BLACK);
}
int main()
{
    img.W = 400;
    img.H = 300;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 225;
            img.pic[y][x][1] = 225;
            img.pic[y][x][2] = 225;
            x++;
        }
        y++;
    }

int tool1 = 1;  
int tool=0;
int r = 0;
int g = 0;
int b = 0;
int startX=0, startY=0,endX=0,endY=0;
bool mousepress=true;
int radius=0;
int length=0;
char direc;
int percentage=0,percentage1=0;;
int thickness=0;
int width=0,height=0;
int textX = 0;
int textY = 0;
char message[100] = "";
bool showText = false;
    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";
    cout << "Press S for shapes"<< endl<<"Press Q to quit"<<endl<< "Press M for mirror"<<endl<<"Press O for border"<<endl<<"Press F for frame"<<endl<<"Press I for tint"<<endl<<"Press J for grey"<<endl<<"Press C for crop"<<endl<<"Press P for Stretch"<<endl<<"Press X for red canvas"<<endl<<"Press W for white canvas"<<endl;
    cout<<endl;
    cout << "Press R for Red, G for Green, B for Blue, K for Black colour"<<endl ;
    while (display(img, 60)) {
        
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        if(is_key_pressed('S'))
        {
             cout<<"Press 1 for pencil, Press 2 for rectangle, Press 3 for circle, Press 4 for line, 5 for triangle, 6 for arcs"<<endl ;
             tool1=readNumber();
             tool=shape(img,tool1);
             if(tool==2)
             {
                cout<<"Enter width: ";
                cin>>width;
                cout<<"Enter height: ";
                cin>>height;
             }
            if(tool==3)
            {
                cout<<"Radius: ";
                cin>>radius;
            }
            if(tool==4)
            {
                cout<<"H for horizontal, V for verticle"<<endl;
                cin>>direc;
                cout<<"Length: ";
                cin>>length;
            }
            if(tool==6)
            {
                 cout<<"Radius: ";
                cin>>radius;
            }
        }
         if(is_key_pressed('M'))
              {
              mirror(img);
              }
        if(is_key_pressed('P'))
        {
            int percentage;
            cout << "Enter stretch percentage: ";
             cin >> percentage;
            stretch(img, percentage);
        }
        if(is_key_pressed('O'))
        {
            border(img,r,g,b);
        }
        if(is_key_pressed('F'))
        {
            cout<<"Enter thickness: ";
            cin>>thickness;
            frame(img,thickness,r,g,b);
        }
        if(is_key_pressed('C'))
    {
           cout<<"Enter Percentage: ";
           cin>>percentage1;
             crop(img,percentage1);
    }
   if(is_key_pressed('T'))
{
    Position pos = get_mouse_pos();

    textX = pos.x;
    textY = pos.y;

    cout << "Enter text: ";
    cin.ignore();
    cin.getline(message, 100);

    tool = 0;
    showText = true;
}
    if(is_key_pressed('I'))
    {
        cout<<"Enter red tint: ";
        cin>>r ;
        cout<<endl;
        cout<<"Enter green tint: ";
        cin>>g;
        cout<<endl;
        cout<<"Enter blue tint: ";
        cin>>b;
        tint(img,r,g,b);
    }
    if(is_key_pressed('J'))
    {
        grey(img);
    }
    if(is_key_pressed('X'))
    {
        red(img);
    }
    if(is_key_pressed('W'))
    {
        white(img);
    }
        if (is_key_pressed('R')) {
            r = 255;
            g = 0;
            b = 0;
        }
        if (is_key_pressed('G')) {
            r = 0;
            g = 255;
            b = 0;
        }
        if (is_key_pressed('B')) {
            r = 0;
            g = 0;
            b = 255;
        }
        if (is_key_pressed('K')) {
            r = 0;
            g = 0;
            b = 0;
        }
        
     
        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (tool==1 && is_mouse_left_down()) {
            Position pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = r;
                        img.pic[py][px][1] = g;
                        img.pic[py][px][2] = b;
                    }
                    dx++;
                }
                dy++;
            }
        }
        if(tool==2 && is_mouse_left_pressed())
        {
            Position pos= get_mouse_pos();
            rectangle(img,pos.x,pos.y,width,height,r,g,b);
        }

        if(tool==3 && is_mouse_left_pressed()) 
        {
            Position cir = get_mouse_pos();
            circle(img,cir.x,cir.y,radius,r,g,b);
        }
        if(tool==4 && is_mouse_left_pressed())
        {
          
            Position li = get_mouse_pos();
           line(img,length,li.x,li.y,direc,r,g,b);
          
        }
        if(tool==5 && is_mouse_left_pressed())
        {
            Position pos = get_mouse_pos();
            triangle(img, pos.x, pos.y, 100, r, g, b);
        }
        if(tool==6 && is_mouse_left_pressed())
        {
             Position pos = get_mouse_pos();
             arc(img, pos.x, pos.y, radius, r, g, b);
        }
        if(showText)
{
    DrawText(message, textX, textY, 20, BLACK);
}
    }
    return 0;
 }



/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
>>>>>>> 8ad81fd680cf63cdf7d1e1699185c4fcd892b8e9
*/