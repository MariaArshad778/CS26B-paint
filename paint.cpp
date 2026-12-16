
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
                          int brushSize = 5;
                          int tool = 0;
           bool waitingForSecondPoint = false;
Position startPos;
                 int clickCount = 0;
Position firstPoint;
                    Position secondPoint;
    cout << "\n===== CS26B PAINT APPLICATION =====\n";
                      cout << "Hold LEFT mouse button: Paint\n";
    cout << "1: Yellow brush\n";
    cout << "2: Red brush\n";
                    cout << "3: Green brush\n";
    cout << "4: Blue brush\n";
    cout << "5: Black brush\n";
  cout << "F: Freehand | L: Line | R: Rectangle | C: Circle\n";
cout << "T: Triangle | E: Eraser\n";
cout << "X: Clear Canvas\n";
cout << "G: Grayscale Filter | V: Red Filter\n";
cout << "I: Tint Filter\n";
cout << "B: Border | N: Frame\n";
cout << "M: Mirror Image\n";
cout << "K: Crop\n";
cout << "S: Scale (50%)\n";
cout << "H: Stretch (2x)\n";
cout << "U: Change Brush Size\n";
cout << "P: Custom RGB Colour" << endl;
    while (display(img, 60))
                     {
                        // Select freehand
                        // Apply grayscale filter
if (is_key_pressed('G'))
{
    grey(img);
    cout << "Grayscale filter applied\n";
}
// Apply red filter
if (is_key_pressed('V'))
{
    red(img);
    cout << "Red filter applied\n";
}
if (is_key_pressed('S'))
{
    scale(img, img.W / 2, img.H / 2);
    cout << "Scale applied\n";
}
if (is_key_pressed('H'))
{
    stretch(img, 2, 2);
    cout << "Stretch applied\n";
}
if (is_key_pressed('U'))
{
    brushSize = read_number();
    cout << "Brush size updated to " << brushSize << endl;
}
// Apply mirror
if (is_key_pressed('M'))
{
    mirror(img);
    cout << "Mirror applied\n";
}
if (is_key_pressed('K'))
{
    tool = 6;
    waitingForSecondPoint = false;
    cout << "Crop selected\n";
}
// Apply tint
if (is_key_pressed('I'))
{
    tint(img, 30, 0, 40);
    cout << "Tint applied\n";
}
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
if (is_key_pressed('T')) {
    tool = 4;
    waitingForSecondPoint = false;
    clickCount = 0;
    cout << "Triangle selected\n";
}
if (is_key_pressed('E')) {
    tool = 5;
    waitingForSecondPoint = false;
    clickCount = 0;
    cout << "Eraser selected\n";
}
if (is_key_pressed('U'))
{
    brushSize = read_number();
}
if (is_key_pressed('P'))
{
    custom_colour(brushR, brushG, brushB);

    cout << "Custom colour selected: R = "
         << (int)brushR << ", G = "
         << (int)brushG << ", B = "
         << (int)brushB << endl;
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
        // Clear canvas
if (is_key_pressed('X'))
{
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
    cout << "Canvas cleared\n";
}
// Apply border
if (is_key_pressed('B'))
{
    border(img, 8, brushR, brushG, brushB);
    cout << "Border applied\n";
}

// Apply frame
if (is_key_pressed('N'))
{
    frame(img, 8, brushR, brushG, brushB);
    cout << "Frame applied\n";
}
        // Quit application
                   if (is_key_pressed('Q'))
        {
            close_display();
        }
        // Paint using selected colour
                          // Freehand drawing
if ((tool == 0 || tool == 5) && is_mouse_left_down())
{
    Position pos = get_mouse_pos();

   int halfSize = brushSize / 2;

int dy = -halfSize;

while (dy <= halfSize)
{
    int dx = -halfSize;

    while (dx <= halfSize)
        {
            int px = pos.x + dx;
            int py = pos.y + dy;

            if (px >= 0 && px < img.W &&
                py >= 0 && py < img.H)
            {
              if (tool == 5) {
    img.pic[py][px][0] = 30;
    img.pic[py][px][1] = 120;
    img.pic[py][px][2] = 220;
}
else {
    img.pic[py][px][0] = brushR;
    img.pic[py][px][1] = brushG;
    img.pic[py][px][2] = brushB;
}
            }

            dx++;
        }

        dy++;
    }
}

// Line, rectangle and circle drawing
// Triangle: click three points
if (tool == 4 && is_mouse_left_pressed()) {
    Position pos = get_mouse_pos();

    if (clickCount == 0) {
        firstPoint = pos;
        clickCount++;
    }
    else if (clickCount == 1) {
        secondPoint = pos;
        clickCount++;
    }
    else {
        triangle(img,
                 firstPoint.x, firstPoint.y,
                 secondPoint.x, secondPoint.y,
                 pos.x, pos.y,
                 brushR, brushG, brushB);

        clickCount = 0;
    }
}

// Other shapes: click first point then second point
              if (tool >= 1 && tool <= 3 && is_mouse_left_pressed())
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
                                       else if (tool == 2) {
      int x1 = startPos.x, y1 = startPos.y;
            int x2 = pos.x, y2 = pos.y;
                             if (x1 > x2) { int temp=x1; x1=x2; x2=temp; }
            if (y1 > y2) { int temp=y1; y1=y2; y2=temp; }
                               rectangle(img, x1, y1, x2, y2,
                      brushR, brushG, brushB);
          }
                           else if (tool == 3)
                            {
                           int dx = pos.x - startPos.x;
            int dy = pos.y - startPos.y;
            int radius = sqrt(dx * dx + dy * dy);
                                 circle(img, startPos.x, startPos.y, radius,
                   brushR, brushG, brushB);
        }
        waitingForSecondPoint = false;
                }
            }
                // Crop: select two opposite corners
if (tool == 6 && is_mouse_left_pressed())
{
    Position pos = get_mouse_pos();

    if (!waitingForSecondPoint)
    {
        startPos = pos;
        waitingForSecondPoint = true;
    }
    else
    {
        int x1 = startPos.x;
        int y1 = startPos.y;
        int x2 = pos.x;
        int y2 = pos.y;

        if (x1 > x2) { int temp = x1; x1 = x2; x2 = temp; }
        if (y1 > y2) { int temp = y1; y1 = y2; y2 = temp; }

        int newW = x2 - x1 + 1;
        int newH = y2 - y1 + 1;

        crop(img, x1, y1, newW, newH);

        waitingForSecondPoint = false;
        tool = 0;

        cout << "Crop applied\n";
    }

}
                     }
return 0;
                     }
                    