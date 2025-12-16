#include <stdio.h>
#include <string.h>
#include "cours.h"

int ajouter_cours(char *filename, cours c)
{
    FILE *f = fopen(filename, "a");
    if (f == NULL)
        return 0;

    fprintf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
            c.id, c.nom, c.h, c.m, c.jour, c.mois, c.annee,
            c.duree, c.categorie, c.coach, c.places, c.lieu);

    fclose(f);
    return 1;
}

int modifier_cours(char *filename, int id, cours nouv)
{
    FILE *f = fopen(filename, "r");
    FILE *ftmp = fopen("temp.txt", "w");
    cours c;
    int trouve = 0;

    if (f == NULL || ftmp == NULL)
        return 0;

    while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s",
                  &c.id, c.nom, &c.h, &c.m, &c.jour, &c.mois, &c.annee,
                  &c.duree, c.categorie, c.coach, &c.places, c.lieu) != EOF)
    {
        if (c.id == id)
        {
            fprintf(ftmp, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                    nouv.id, nouv.nom, nouv.h, nouv.m, nouv.jour,
                    nouv.mois, nouv.annee, nouv.duree, nouv.categorie,
                    nouv.coach, nouv.places, nouv.lieu);
            trouve = 1;
        }
        else
        {
            fprintf(ftmp, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                    c.id, c.nom, c.h, c.m, c.jour,
                    c.mois, c.annee, c.duree, c.categorie, c.coach, c.places, c.lieu);
        }
    }

    fclose(f);
    fclose(ftmp);

    remove(filename);
    rename("temp.txt", filename);

    return trouve;
}
int supprimer_cours(char *filename, int id)
{
    FILE *f = fopen(filename, "r");
    FILE *ftmp = fopen("temp.txt", "w");
    cours c;
    int trouve = 0;

    if (f == NULL || ftmp == NULL)
        return 0;

    while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s",
                  &c.id, c.nom, &c.h, &c.m, &c.jour, &c.mois, &c.annee,
                  &c.duree, c.categorie, c.coach, &c.places, c.lieu) != EOF)
    {
        if (c.id == id)
            trouve = 1;
        else
            fprintf(ftmp, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                    c.id, c.nom, c.h, c.m, c.jour,
                    c.mois, c.annee, c.duree, c.categorie, c.coach, c.places, c.lieu);
    }

    fclose(f);
    fclose(ftmp);

    remove(filename);
    rename("temp.txt", filename);

    return trouve;
}

cours chercher_cours(char *filename, int id)
{
    FILE *f = fopen(filename, "r");
    cours c;

    if (f == NULL)
    {
        c.id = -1;
        return c;
    }

    while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s",
                  &c.id, c.nom, &c.h, &c.m, &c.jour, &c.mois, &c.annee,
                  &c.duree, c.categorie, c.coach, &c.places, c.lieu) != EOF)
    {
        if (c.id == id)
        {
            fclose(f);
            return c;
        }
    }

    fclose(f);
    c.id = -1;
    return c;
}

