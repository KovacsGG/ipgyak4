#include "vector.h"
#include <stdlib.h>
#include <string.h>

Vec vec_new(size_t elem_size) {
    /*
    Vec v;
    v.size = 0;
    v.data = NULL;
    */
   Vec v;
   v.data = malloc(elem_size);
   // Hívónak ellenőriznie kell, hogy v.data nem NULL
   v.t_size = elem_size;
   v.size = 0;
   v.cap = 1;
   return v;
}

Vec *vec_push(Vec *v, void *val) {
    if (v->size == v->cap) {
        void *ptr = realloc(v->data, v->t_size * v->cap * 2);
        if (!ptr) return NULL;
        v->cap *= 2;
        v->data = ptr;
    }
    memcpy(v->data + v->size * v->t_size, val, v->t_size);
    //v->data[v->size * v->t_size] = *(char*)val;
    ++v->size;
    return v;
}

void * vec_at(Vec *v, size_t i) {
    return v->data + (i * v->t_size);
}

void vec_free(Vec *v) {
    free(v->data);
}
