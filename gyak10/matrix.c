#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>

void mtx_init(Matrix *mtx) {
    mtx->e = malloc(sizeof (double) * mtx->n * mtx->m);
    if (!mtx->e) return;
    for (int row = 0; row < mtx->m; ++row){
        for (int col = 0; col < mtx->n; ++col){
            mtx->e[row * mtx->n + col] = 0;
        }
    }
}

void mtx_set(Matrix * mtx, int row, int col, double e) {
    mtx->e[row * mtx->n + col] = e;
}

void mtx_print(Matrix *mtx) {
    for (int row = 0; row < mtx->m; ++row){
        for (int col = 0; col < mtx->n; ++col){
            printf("%g ", mtx->e[row * mtx->n + col]);
        }
        printf("\n");
    }
}

Matrix mtx_from_file(FILE *f) {
    Matrix mtx;
    int n, m;
    fscanf(f, "%d %d", &n, &m);
    mtx.n = n;
    mtx.m = m;
    mtx_init(&mtx);
    for (int row = 0; row < m; ++row)
        for (int col = 0; col < n; ++col) {
            double t;
            if (!fscanf(f, "%lf", &t)) t = 0;
            mtx_set(&mtx, row, col, t);
        }
    return mtx;
}

void mtx_free(Matrix *mtx) {
    free(mtx->e);
}