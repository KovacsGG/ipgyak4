#include "char_vector.h"
#include <stdlib.h>
#include <string.h>

Vec vec_new() {
    /*
    Vec v;
    v.size = 0;
    v.data = NULL;
    */
   Vec v;
   v.data = malloc(sizeof(char*));
   // Hívónak ellenőriznie kell, hogy v.data nem NULL
   v.size = 0;
   v.cap = 1;
   return v;
}

Vec *vec_push(Vec *v, char *val) {
    if (v->size == v->cap) {
        void *ptr = realloc(v->data, sizeof(char*) * v->cap * 2);
        if (!ptr) return NULL;
        v->cap *= 2;
        v->data = ptr;
    }
    v->data[v->size] = val;
    ++v->size;
    return v;
}

char *vec_at(Vec *v, size_t i) {
    return v->data[i];
}

void vec_free(Vec *v) {
    free(v->data);
}
