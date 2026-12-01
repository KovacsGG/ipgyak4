#ifndef CANVAS_H
#define CANVAS_H
#include "colors.h"
/*
(0,0)
________
|       |
|       |
|       |
|_______|(w,h)
*/
typedef struct {
    unsigned width, height;
    color_e * data;
} canvas;


typedef struct {
    unsigned x1, y1, x2, y2;
    color_e color;
} rectangle;

canvas canvas_new(unsigned width, unsigned height, color_e bg);

void canvas_free(canvas * c);

void canvas_print(canvas *c);

color_e color_converter(char * color);

void canvas_fill(canvas * c, rectangle * rect);

#endif