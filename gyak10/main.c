#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>


int main() {
    Matrix mtx;
    mtx.n = 3;
    mtx.m = 3;

    mtx_init(&mtx);
    mtx_print(&mtx);

    for (int col = 0; col < mtx.n; ++col)
        for (int row = 0; row < mtx.m; ++row) {
            mtx_set(&mtx, row, col, row * mtx.n + col);
        }
    
    mtx_print(&mtx);
    mtx_free(&mtx);
    
    FILE * f = fopen("./a.mtx", "r");
    if (!f) return 1;
    
    Matrix a = mtx_from_file(f);
    fclose(f);
    
    mtx_print(&a);
    mtx_free(&a);

    
    return 0;
}