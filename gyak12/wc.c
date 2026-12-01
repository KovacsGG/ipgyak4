/*
Írj programot, ami paranacssori argumentumban megkapja egy fájl relatív elérési útját, és kiírja a fájlban előforduló szavak előfordulásának számát csökkenő sorrendben.
Részek:
1) fájl megnyitása
2) szavanként olvasás (figyeljünk, hogy mekkora helyet foglalunk a szónak!)
3) feldolgozás alatt lévő szó megkeresése az adatszerkezetben
4) ...
*/
#include "char_vector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int vec_search(Vec *v, char *string){
    size_t i = 0;
    while (i < v->size){
        if (strcmp(v->data[i], string) == 0)
            return i;
        ++i;
    }
    return -1;
}

int main(int argc, char **argv) {
    // fájlbeolvasás
    if (argc < 2) {
        fprintf(stderr, "No input\n");
        return 1;
    }
    FILE * in = fopen(argv[1], "r");
    // sikerült megnyitni?
    
    Vec words = vec_new();
    
    // 1. ciklus: egyedi szavak
    //char word[512];
    size_t word_cap = 16;
    size_t len = 0;
    char * word = malloc(sizeof(char) * word_cap);
    int c;
    while ((c = fgetc(in)) == EOF) {
        if (word_cap == len) {
            char * p = realloc(word, sizeof(char) * word_cap * 2);
            if (!p) return 1;
            word = p;
        }
        if (c == ' ' || c == '\n' || c == '-') { // ...
            word[len++] = '\0';
            if (vec_search(&words, word) == -1) {
                char *p = malloc(sizeof(char) * len);
                // sikerült a foglalás?
                strcpy(p, word);
                vec_push(&words, p);
            }
            len = 0;
        } else {
            word[len++] = c;
        }
    }
    
    // definiálunk egy megfelelő méretű int tömböt
    int *counts = calloc(words.size, sizeof(int));
    // sikerült a foglalás?
    
    // visszamegyünk a fájl elejére
    //fseek(in, 0, SEEK_SET);
    //clearerr(in);
    rewind(in);
    
    // 2. ciklus: előfordulások megszámolása
    len = 0;
    while ((c = fgetc(in)) == EOF) {
        int i;
        if (c == ' ' || c == '\n' || c == '-') {
            word[len++] = '\0';
            if ((i = vec_search(&words, word)) != -1) { // óvatosságból itt hagyhatjuk
                counts[i] += 1;
            }
            len = 0;
        } else {
            word[len++] = c;
        }
    }
    fclose(in);
    free(word);

    // rendezés


    // kiírás
    for (size_t i = 0; i < words.size; ++i) {
        printf("%s: %i\n", vec_at(&words, i), counts[i]);
    }

    //felszabadítás
    for (size_t i = 0; i < words.size; ++i) {
        free(vec_at(&words, i));
    }
    vec_free(&words);
    free(counts);

    return 0;
}