#include "canvas.h"
#include "colors.h"
#include <stdlib.h>
#include <stdio.h>

canvas canvas_load_from_file(char * path) {
    FILE * f = fopen(path, "r");
    if (!f) {
        perror("Couldn't open file");
        exit(3);
    }
    unsigned width, height;
    char bg[10];
    fscanf(f, "%u %u %s", &width, &height, bg);
    canvas c = canvas_new(width, height, color_converter(bg));
    if (!c.data) return c;
    unsigned x1, y1, x2, y2;
    while (fscanf(f, "%u %u %u %u %s", &x1, &y1, &x2, &y2, bg) == 5) {
        rectangle r = {x1, y1, x2, y2, color_converter(bg)};
        canvas_fill(&c, &r);
    }

    fclose(f);
    return c;
}

int main(int argc, char ** argv) {
    if (argc == 4) {
        unsigned width = strtoul(argv[1], &argv[1], 10);
        // scanff(argv[1], "%u", &width);
        unsigned heigth = strtoul(argv[2], &argv[2], 10);
        rectangle r = {1, 1, 2, 1, COLOR_BLACK};
        canvas a = canvas_new(width, heigth, color_converter(argv[3]));
        if (!a.data) return 1;

        canvas_fill(&a, &r);
        canvas_print(&a);
        canvas_free(&a);

    } else if (argc == 2) {
        canvas c = canvas_load_from_file(argv[1]);
        if (!c.data) return 1;
        canvas_print(&c);
        canvas_free(&c);
    } else {
        fprintf(stderr, "Provide one path or a width, height and background color!\n");
        return 2;
    }
    return 0;
}