
#include <cmath>
#include "image_functions.h"
#include "picture.h"
    #include "helper.h"
#include <iostream>
using namespace std;
 Picture img;
            int main()
{
    img.W = 400;
                 img.H = 300;
    int y = 0;
                 while (y < img.H)
              {
        int x = 0;
                while (x < img.W)
        {
            img.pic[y][x][0] = 30;
                  img.pic[y][x][1] = 120;
            img.pic[y][x][2] = 220;
                  x++;
                   }
        y++;
    }
             unsigned char brushR = 255;
    unsigned char brushG = 255;
                          unsigned char brushB = 0;
                          int tool = 0;
            bool waitingForSecondPoint = false;
           Position startPos;
    cout << "\n===== CS26B PAINT APPLICATION =====\n";
                      cout << "Hold LEFT mouse button: Paint\n";
    cout << "1: Yellow brush\n";
    cout << "2: Red brush\n";
                    cout << "3: Green brush\n";
    cout << "4: Blue brush\n";
    cout << "5: Black brush\n";
    cout << "F: Freehand | L: Line | R: Rectangle | C: Circle\n";
                      cout << "Q: Quit\n";
    while (display(img, 60))
                     {
                        // Select freehand
if (is_key_pressed('F'))
{
    tool = 0;
    waitingForSecondPoint = false;
    cout << "Freehand selected\n";
}

// Select line
if (is_key_pressed('L'))
{
    tool = 1;
    waitingForSecondPoint = false;
    cout << "Line selected\n";
}

// Select rectangle
if (is_key_pressed('R'))
{
    tool = 2;
    waitingForSecondPoint = false;
    cout << "Rectangle selected\n";
}
// Select circle
if (is_key_pressed('C'))
{
    tool = 3;
    waitingForSecondPoint = false;
    cout << "Circle selected\n";
}
        // Select yellow
                    if (is_key_pressed('1'))
        {
            brushR = 255;
                      brushG = 255;
            brushB = 0;
            cout << "Yellow selected\n";
                           }
        // Select red
        if (is_key_pressed('2'))
                       {
            brushR = 255;
                          brushG = 0;
            brushB = 0;
            cout << "Red selected\n";
        }
        // Select green
                      if (is_key_pressed('3'))
        {
                          brushR = 0;
            brushG = 255;
            brushB = 0;
                               cout << "Green selected\n";
        }
        // Select blue
                        if (is_key_pressed('4'))
        {
            brushR = 0;
                           brushG = 0;
            brushB = 255;
                      cout << "Blue selected\n";
        }
        // Select black
        if (is_key_pressed('5'))
                     {
            brushR = 0;
            brushG = 0;
    brushB = 0;
                     cout << "Black selected\n";
        }
        // Quit application
                   if (is_key_pressed('Q'))
        {
            close_display();
        }
        // Paint using selected colour
                          // Freehand drawing
if (tool == 0 && is_mouse_left_down())
{
    Position pos = get_mouse_pos();

    int dy = -2;

    while (dy <= 2)
    {
        int dx = -2;

        while (dx <= 2)
        {
            int px = pos.x + dx;
            int py = pos.y + dy;

            if (px >= 0 && px < img.W &&
                py >= 0 && py < img.H)
            {
                img.pic[py][px][0] = brushR;
                img.pic[py][px][1] = brushG;
                img.pic[py][px][2] = brushB;
            }

            dx++;
        }

        dy++;
    }
}

// Line, rectangle and circle drawing
if (tool != 0 && is_mouse_left_pressed())
{
               Position pos = get_mouse_pos();
    if (!waitingForSecondPoint)
    {
        startPos = pos;
                   waitingForSecondPoint = true;
    }
    else
    {
        if (tool == 1)
        {
                          line(img, startPos.x, startPos.y,
                 pos.x, pos.y, brushR, brushG, brushB);
        }        
        else if (tool == 2)
        {
            int x1 = startPos.x;
            int y1 = startPos.y;
            int x2 = pos.x;
            int y2 = pos.y;
            // Ensure coordinates are in the correct order
                             if (x1 > x2)
            {
        int temp = x1;
                x1 = x2;
                       x2 = temp;
            }
            if (y1 > y2)
            {
                int temp = y1;
                y1 = y2;
                y2 = temp;
                         }

            rectangle(img, x1, y1, x2, y2,
                                  brushR, brushG, brushB);
                 }
              else if (tool == 3)
        {
            int dx = pos.x - startPos.x;
                       int dy = pos.y - startPos.y;
            int radius = sqrt(dx * dx + dy * dy);
  circle(img, startPos.x, startPos.y,
                   radius, brushR, brushG, brushB);
        }
                  waitingForSecondPoint = false;
                    }
}
                     }
    return 0;
}
