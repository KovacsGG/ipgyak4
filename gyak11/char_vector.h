#include <stddef.h>

typedef struct {
    char **data;
    size_t size;
    size_t cap;
} Vec;

Vec vec_new();

Vec *vec_push(Vec *v, char *val);

char *vec_at(Vec *v, size_t i);

void vec_free(Vec *v);