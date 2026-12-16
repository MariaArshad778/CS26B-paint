#include <iostream>
using namespace std;
#include <cmath>
#include <cstdlib>
#include <cstdlib>
#ifndef IMAGE_FUNCTIONS_H
#define IMAGE_FUNCTIONS_H
#include "picture.h"
void grey(Picture &img)
           {
           int y = 0;
    while (y < img.H)
    {
  int x = 0;
                while (x < img.W)
        {
             int avg = (img.pic[y][x][0] +
                     img.pic[y][x][1] +
                             img.pic[y][x][2]) / 3;
      img.pic[y][x][0] = avg;
                      img.pic[y][x][1] = avg;
                              img.pic[y][x][2] = avg;
            x++;
                 }
 y++;
    }
               }
               void red(Picture &img)
{
                int y = 0;
    while (y < img.H)
              {
                 int x = 0;
                 while (x < img.W)
        {
                     img.pic[y][x][1] = 0;
     img.pic[y][x][2] = 0;

   x++;
                }
        y++;
                }
}
void tint(Picture &img, int r, int g, int b)
  {
              int y = 0;
    while (y < img.H)
        {
              int x = 0;
        while (x < img.W)
        {
         int nr = img.pic[y][x][0] + r;
              int ng = img.pic[y][x][1] + g;
            int nb = img.pic[y][x][2] + b;
    if (nr > 255) nr = 255;
            if (ng > 255) ng = 255;
         if (nb > 255) nb = 255;
               if (nr < 0) nr = 0;
      if (ng < 0) ng = 0;
            if (nb < 0) nb = 0;
          img.pic[y][x][0] = nr;
      img.pic[y][x][1] = ng;
    img.pic[y][x][2] = nb;
              x++;
                 }
        y++;
            }
}
void line(Picture &img, int x1, int y1, int x2, int y2,
          unsigned char r, unsigned char g, unsigned char b)
               {
                    int dx = x2 - x1;
    int dy = y2 - y1;
            int steps = abs(dx);
    if (abs(dy) > steps)
        steps = abs(dy);
               if (steps == 0)
                    steps = 1;
    int i = 0;
                while (i <= steps)
                   {
                     int x = x1 + dx * i / steps;
        int y = y1 + dy * i / steps;
                 if (x >= 0 && x < img.W && y >= 0 && y < img.H)
                 {
            img.pic[y][x][0] = r;
                    img.pic[y][x][1] = g;
                     img.pic[y][x][2] = b;
        }
              i++;
                      }
     }
void rectangle(Picture &img, int x1, int y1, int x2, int y2,
                 unsigned char r, unsigned char g, unsigned char b)
        {
    int x = x1;
              while (x <= x2)
 {
          line(img, x, y1, x, y1, r, g, b);
            line(img, x, y2, x, y2, r, g, b);
  x++;
           }
   int y = y1;
             while (y <= y2)
                {
                     line(img, x1, y, x1, y, r, g, b);
            line(img, x2, y, x2, y, r, g, b);
  y++;
         }
        }
          void circle(Picture &img, int cx, int cy, int radius,
                unsigned char r, unsigned char g, unsigned char b)
            {
    int y = -radius;
            while (y <= radius)
               {
                 int x = -radius;
        while (x <= radius)
                   {
       if (x * x + y * y <= radius * radius)
            {
                         int px = cx + x;
                      int py = cy + y;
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
            void triangle(Picture &img, int x1, int y1,
      int x2, int y2, int x3, int y3,
                  unsigned char r, unsigned char g, unsigned char b)
            {
    line(img, x1, y1, x2, y2, r, g, b);
              line(img, x2, y2, x3, y3, r, g, b);
                          line(img, x3, y3, x1, y1, r, g, b);
}
            void arc(Picture &img, int cx, int cy, int radius,
         int startAngle, int endAngle,
         unsigned char r, unsigned char g, unsigned char b)
                      {
 const double PI = 3.14159265;
                   int angle = startAngle;
             while (angle <= endAngle)
         {
                    double rad = angle * PI / 180.0;
        int x = cx + radius * cos(rad);
                   int y = cy + radius * sin(rad);
                   if (x >= 0 && x < img.W && y >= 0 && y < img.H)
 {
            img.pic[y][x][0] = r;
                       img.pic[y][x][1] = g;
                       img.pic[y][x][2] = b;
        }
  angle++;
               }
    }
       void shape(Picture &img, int x[], int y[], int points,
 unsigned char r, unsigned char g, unsigned char b)
              {
    int i = 0;
                 while (i < points - 1)
              {
 line(img, x[i], y[i], x[i + 1], y[i + 1], r, g, b);
        i++;
              }
            line(img, x[points - 1], y[points - 1],
    x[0], y[0], r, g, b);
               }
             void text(Picture &img, int x, int y, char ch,
   unsigned char r, unsigned char g, unsigned char b)
          {
               int pattern[7][5] =
                {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1}
             };
               if (ch == 'A' || ch == 'a')
                {
        int row = 0;
               while (row < 7)
  {
                    int col = 0;
    while (col < 5)
                       {
                if (pattern[row][col] == 1)
                {
                    int dy = 0;
      while (dy < 5)
                       {
                        int dx = 0;
                              while (dx < 5)
 {
         int px = x + col * 5 + dx;
                   int py = y + row * 5 + dy;
                            if (px >= 0 && px < img.W &&
         py >= 0 && py < img.H)
               {
                                img.pic[py][px][0] = r;
            img.pic[py][px][1] = g;
                                img.pic[py][px][2] = b;
                            }
                 dx++;
                                 }
                        dy++;
         }
                }
                col++;
            }
                       row++;
                       }
           }
}
            void crop(Picture &img, int startX, int startY, int newW, int newH)
            {
                   if (startX < 0 || startY < 0 ||
        newW <= 0 || newH <= 0 ||
        startX + newW > img.W ||
                                      startY + newH > img.H)
                    {    
                         return;
    }
    int y = 0;
                  while (y < newH)
                  {
        int x = 0;
      while (x < newW)
          {
                                  int c = 0;
                while (c < 3)
            {
                         img.pic[y][x][c] =
   img.pic[startY + y][startX + x][c];
                c++;
                           }
            x++;
                          }

        y++;
                 }
                     img.W = newW;
    img.H = newH;
}
            void mirror(Picture &img)
           {
    int y = 0;
                    while (y < img.H)
        {
                   int left = 0;
        int right = img.W - 1;
                    while (left < right)
 {
            int c = 0;
                while (c < 3)
                      {
                unsigned char temp = img.pic[y][left][c];
                       img.pic[y][left][c] = img.pic[y][right][c];
                         img.pic[y][right][c] = temp;
                c++;
                             }
     left++;
            right--;
                     }
        y++;
    }
}
                 void scale(Picture &img, int newW, int newH)
             {
                       if (newW <= 0 || newH <= 0 ||
        newW > 1000 || newH > 1000)
                   {
        return;
    }
              int oldW = img.W;
    int oldH = img.H;
                          static unsigned char original[1000][1000][3];
    int y = 0;
                 while (y < oldH)
               {
        int x = 0;
        while (x < oldW)
                     {
    int c = 0;
            while (c < 3)
                          {
                original[y][x][c] = img.pic[y][x][c];
                c++;
  }
            x++;
        }

        y++;
    }
                     y = 0;
    while (y < newH)
    {
                int x = 0;
        while (x < newW)
        {
            int oldY = y * oldH / newH;
                       int oldX = x * oldW / newW;
            int c = 0;
                        while (c < 3)
                          {
     img.pic[y][x][c] = original[oldY][oldX][c];
                   c++;
   }
 x++;
        }
        y++;
                 }
    img.W = newW;
                   img.H = newH;
}
            void stretch(Picture &img, int horizontalFactor, int verticalFactor)
                   {
                     if (horizontalFactor <= 0 || verticalFactor <= 0)
        return;
    int oldW = img.W;
                 int oldH = img.H;
                 int newW = oldW * horizontalFactor;
    int newH = oldH * verticalFactor;
                            if (newW > 1000 || newH > 1000)
        return;
                     static unsigned char original[1000][1000][3];
    int y = 0;
                          while (y < oldH)
    {
        int x = 0;
        while (x < oldW)
        {
            int c = 0;

                          while (c < 3)
                         {
  original[y][x][c] = img.pic[y][x][c];
                c++;
            }
                           x++;
                          }
        y++;
    }

    // Expand each pixel
    y = 0;

    while (y < newH)
    {
        int x = 0;

        while (x < newW)
        {
                               int oldY = y / verticalFactor;
            int oldX = x / horizontalFactor;
            int c = 0;
                     while (c < 3)
       {
                                img.pic[y][x][c] = original[oldY][oldX][c];
                c++;
            }
            x++;
        }
                     y++;
    }
                     img.W = newW;
    img.H = newH;
        }
                             void border(Picture &img, int thickness,
            unsigned char r, unsigned char g, unsigned char b)
                             {
    if (thickness <= 0)
                return;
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
                  void frame(Picture &img, int thickness,
      unsigned char r, unsigned char g, unsigned char b)
               {
                    if (thickness <= 0 || thickness * 2 >= img.W ||
        thickness * 2 >= img.H)
                              return;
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
   else if (x < thickness * 2 ||
                     x >= img.W - thickness * 2 ||
                                     y < thickness * 2 ||
             y >= img.H - thickness * 2)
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
int read_number()
{
             int number;
    cout << "Enter brush size (1-30): ";
    cin >> number;
                        while (number < 1 || number > 30)
    {
                      cout << "Enter a number between 1 and 30: ";
        cin >> number;
                     }
    return number;
}
           int read_rgb_value()
          {
              int value;
                    cout << "Enter RGB value (0-255): ";
    cin >> value;
    while (value < 0 || value > 255)
                   {
        cout << "Invalid value. Enter a number between 0 and 255: ";
                           cin >> value;
    }
        return value;
                    }
                    void custom_colour(unsigned char &r, unsigned char &g, unsigned char &b)
                    {
           cout << "Enter RED value: ";
    r = read_rgb_value();
                     cout << "Enter GREEN value: ";
          g = read_rgb_value();
                 cout << "Enter BLUE value: ";
    b = read_rgb_value();
        }
#endif