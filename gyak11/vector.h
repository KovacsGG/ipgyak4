#include <stddef.h>

typedef struct {
    char *data;
    size_t t_size;
    size_t size;
    size_t cap;
} Vec;

Vec vec_new(size_t element_size);

Vec *vec_push(Vec *v, void *val);

void *vec_at(Vec *v, size_t i);

void vec_free(Vec *v);