#include <stdio.h>
#include <string.h>
#include "supprimer.h"
#include "cours.h"

int supprimer_cours(char *filename, int id)
{
    FILE *f = fopen(filename, "r");
    FILE *temp = fopen("temp.txt", "w");

    if (f == NULL || temp == NULL)
        return 0;

    cours c;
    int trouve = 0;

    while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                  &c.id, c.nom,
                  &c.h, &c.m,
                  &c.jour, &c.mois, &c.annee,
                  &c.duree,
                  c.categorie, c.coach,
                  &c.places, c.lieu) != EOF)
    {
        if (c.id != id)
            fprintf(temp, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                    c.id, c.nom,
                    c.h, c.m,
                    c.jour, c.mois, c.annee,
                    c.duree,
                    c.categorie, c.coach,
                    c.places, c.lieu);
        else
            trouve = 1;
    }

    fclose(f);
    fclose(temp);

    remove(filename);
    rename("temp.txt", filename);

    return trouve;
}

