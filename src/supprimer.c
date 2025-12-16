#include <stdio.h>
#include <stdlib.h>
#include "supprimer.h"

int supprimer_cours(const char *filename, int id) {
    FILE *f = fopen(filename, "r");
    FILE *ftmp = fopen("temp.txt", "w");
    int trouve = 0;
    if (!f || !ftmp) return 0;
    int cid, h, m, jour, mois, annee, duree, places;
    char nom[50], categorie[50], coach[50], lieu[50];
    while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s",
                  &cid, nom, &h, &m, &jour, &mois, &annee, &duree,
                  categorie, coach, &places, lieu) != EOF) {
        if (cid == id) {
            trouve = 1;
        } else {
            fprintf(ftmp, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                    cid, nom, h, m, jour, mois, annee, duree,
                    categorie, coach, places, lieu);
        }
    }
    fclose(f);
    fclose(ftmp);
    remove(filename);
    rename("temp.txt", filename);
    return trouve;
}

