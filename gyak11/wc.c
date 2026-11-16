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
    char word[512];
    while (fscanf(in, "%s", word) == 1) {
        if (vec_search(&words, word) == -1) {
            char *p = malloc(strlen(word) + 1);
            strcpy(p, word);
            // sikerült a foglalás?
            vec_push(&words, p);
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
    while (fscanf(in, "%s", word) == 1) {
        int i;
        if ((i = vec_search(&words, word)) != -1) { // óvatosságból itt hagyhatjuk
            counts[i] += 1;
        }
    }
    fclose(in);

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