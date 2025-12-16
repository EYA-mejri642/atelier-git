#ifndef COURS_H
#define COURS_H

typedef struct 
{
    int id;
    char nom[50];
    int h, m;
    int jour, mois, annee;
    int duree;
    char categorie[50];
    char coach[50];
    int places;
    char lieu[50];
} cours;

int ajouter_cours(char *filename, cours c);
int modifier_cours(char *filename, int id, cours c);
int supprimer_cours(char *filename, int id);
cours chercher_cours(char *filename, int id);

#endif



