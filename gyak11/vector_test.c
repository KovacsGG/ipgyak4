#include <stdio.h>
#include "vector.h"

int main() {
    Vec v = vec_new(sizeof (int));
    if (!v.data) {
        fprintf(stderr, "Out of memory\n");
        return 1;
    }
    
    for (int i = 0; i < 10; ++i) {
        int t = i * 2;
        vec_push(&v, &t);

    }
    for (int i = 9; i >= 0; --i) {
        printf("%i\n", *(int*)vec_at(&v, i));
    }
    vec_free(&v);
}