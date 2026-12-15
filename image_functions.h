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
#endif