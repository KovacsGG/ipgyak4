#include "colors.h"
#include "canvas.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


canvas canvas_new(unsigned width, unsigned height, color_e bg) {
    canvas c;
    c.width = width;
    c.height = height;
    c.data = malloc(sizeof (color_e) * width * height);
    if (!c.data) {
        fprintf(stderr, "OOM\n");
        return (canvas) {0, 0, NULL};
    }
    for (unsigned i = 0; i < width * height; ++i) {
        // c.data[i] == *(c.data + i)
        c.data[i] = bg;
    }

    return c;
}

void canvas_free(canvas * c) {
    free(c->data);
}

void canvas_print(canvas *c) {
    for (unsigned row = 0; row < c->height; ++row) {
        for (unsigned col = 0; col < c->width; ++ col)
            print_in_color(c->data[c->width * row + col]);
        printf("\n");
    }
}

color_e color_converter(char * color) {
    if (!strcmp(color, "black"  )) return COLOR_BLACK;
    if (!strcmp(color, "blue"   )) return COLOR_BLUE;
    if (!strcmp(color, "red"    )) return COLOR_RED;
    if (!strcmp(color, "magenta")) return COLOR_MAGENTA;
    if (!strcmp(color, "green"  )) return COLOR_GREEN;
    if (!strcmp(color, "cyan"   )) return COLOR_CYAN;
    if (!strcmp(color, "yellow" )) return COLOR_YELLOW;
    if (!strcmp(color, "white"  )) return COLOR_WHITE;
    // Valami alapértelmezés, ha ismeretlen a szín
    return COLOR_MAGENTA;
}

// alternatív, igényes megoldás
color_e color_converter2(char *color) {
    // Milyen memóriaterületre mutatnak a lookup elemeinek str pointerei?
    struct {char* str; color_e color} lookup[] = {
        {"black", COLOR_BLACK},
        {"blue", COLOR_BLUE},
        {"red", COLOR_RED},
        {"magenta", COLOR_MAGENTA},
        {"green", COLOR_GREEN},
        {"cyan", COLOR_CYAN},
        {"yellow", COLOR_YELLOW},
        {"white", COLOR_WHITE},
    };
    for (size_t i = 0; i < sizeof lookup / sizeof lookup[0]; ++i)
        if (!strcmp(lookup[i].str, color)) return lookup[i].color;
    // Valami alapértelmezés, ha ismeretlen a szín
    return COLOR_MAGENTA;
}

unsigned min(unsigned a, unsigned b) {
    return a < b ? a : b;
}

void canvas_fill(canvas * c, rectangle * rect) {
    for (unsigned row = rect->y1; row <= min(rect->y2, c->height); ++row)
        for (unsigned col = rect->x1; col <= min(rect->x2, c->width); ++col)
            c->data[c->width * row + col] = rect->color;
}
