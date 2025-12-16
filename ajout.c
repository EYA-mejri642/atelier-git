#include <stdio.h>
#include <string.h>
#include "cours.h"

int ajouter_cours(char *filename, cours c)
{
    FILE *f = fopen(filename, "a"); // ouvrir en mode append
    if (f == NULL)
        return 0; // erreur d'ouverture

    fprintf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
            c.id,
            c.nom,
            c.h,
            c.m,
            c.jour,
            c.mois,
            c.annee,
            c.duree,
            c.categorie,
            c.coach,
            c.places,
            c.lieu);

    fclose(f);
    return 1; // ajouté avec succès
}

