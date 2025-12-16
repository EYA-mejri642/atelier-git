
#include <stdio.h>
#include <string.h>
#include "inscription.h"

void initialiserCours(Cours *c, const char *nom, const char *centre, const char *niveau, int duree, int places) {
    strcpy(c->nom, nom);
    strcpy(c->centre, centre);
    strcpy(c->niveau, niveau);
    c->duree = duree;
    c->places_restantes = places;
}

void enregistrerCours(Cours c, const char *nomFichier) {
    FILE *f = fopen(nomFichier, "a");
    if (f != NULL) {
        fprintf(f, "Nom: %s\nCentre: %s\nNiveau: %s\nDurée: %d\nPlaces restantes: %d\n\n",
                c.nom, c.centre, c.niveau, c.duree, c.places_restantes);
        fclose(f);
    }
}

int inscrireMembre(Cours *c, const char *nomMembre, const char *prenomMembre) {
    if (c->places_restantes > 0) {
        c->places_restantes--;
        FILE *f = fopen("inscriptions.txt", "a");
        if (f != NULL) {
            fprintf(f, "Membre: %s %s | Cours: %s\n", nomMembre, prenomMembre, c->nom);
            fclose(f);
            printf("Inscription réussie pour %s %s au cours %s.\n", nomMembre, prenomMembre, c->nom);
            return 1;
        }
    }
    printf("Plus de places disponibles pour ce cours.\n");
    return 0;
}

void afficherMenu() {
    printf("\n--- Menu ---\n");
    printf("1. Inscrire un membre\n");
    printf("2. Quitter\n");
    printf("Votre choix : ");
}

      


