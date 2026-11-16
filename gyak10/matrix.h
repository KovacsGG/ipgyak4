#pragma once
#define MAX_N 32
#include <stdio.h>

typedef struct {
    int n, m;
    double * e;
} Matrix;

void mtx_init(Matrix *);
void mtx_set(Matrix * mtx, int row, int col, double e);
void mtx_print(Matrix * mtx);
Matrix mtx_from_file(FILE *f );
void mtx_free(Matrix *mtx);

// 1. Kiírja a fájlba a kapott mátrixot
void mtx_fprintf(Matrix * mtx, FILE * f);
// 2. Refaktoriáld a mtx_print fv-t, hogy mtx_fprintf-et használja
// 3. Új mátrix nem definiált elemekkel
Matrix mtx_new(int n, int m);
// 4. Felszabadítja a mátrix elemei által foglalt területet (ha volt), majd az új méretnek megfelelő fogalást végez. A művelet után a mátrix elemei nem definiáltak. Adj vissza NULL ptr-t, ha a foglalás sikertelen, egyébként mtx-et.
Matrix * mtx_resize(Matrix * mtx, int n, int m);