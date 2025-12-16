
#include <stdio.h>

#include <string.h>

#include "cours.h"
int ajouter_cours(char *filename, cours c)

{

 FILE *f = fopen(filename, "a");

if (f == NULL)

return 0;
fprintf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",

c.id, c.nom, c.heure, c.minute, c.jour, c.mois, c.annee,

c.duree, c.type, c.entraineur, c.nb_places, c.centre);

 fclose(f);

return 1;

}
int modifier_cours(char *filename, int id, cours nouv){
cours c;
 FILE *f = fopen(filename, "r");

 FILE *f2 = fopen("tmp.txt", "w");


int tr = 0;

if (f != NULL && f2 != NULL)

 {

while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",

&c.id, c.nom, &c.heure, &c.minute, &c.jour, &c.mois,

&c.annee, &c.duree, c.type, c.entraineur, &c.nb_places, c.centre) != EOF)

{
}
if (c.id == id)

{

fprintf(f2, "%d %s %d %d %d %d %d %d %s %s %d %s\n",

nouv.id, nouv.nom, nouv.heure, nouv.minute, nouv.jour, nouv.mois,

nouv.annee, nouv.duree, nouv.type, nouv.entraineur, nouv.nb_places,
nouv.centre);
 tr = 1;

}
else

{

fprintf(f2, "%d %s %d %d %d %d %d %d %s %s %d %s\n",

c.id, c.nom, c.heure, c.minute, c.jour, c.mois,

c.annee, c.duree, c.type, c.entraineur, c.nb_places, c.centre);

}

}
fclose(f);

fclose(f2);

remove(filename);

rename("tmp.txt", filename);



return tr;

 

int supprimer_cours(char *filename, int id)

{
cours c ;
 FILE *f = fopen(filename, "r");

 FILE *f2 = fopen("tmp.txt", "w");


int tr = 0;

if (f != NULL && f2 != NULL)

 {

while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",

&c.id, c.nom, &c.heure, &c.minute, &c.jour, &c.mois,&c.annee, &c.duree, c.type, c.entraineur, &c.nb_places, c.centre) != EOF)

{

if (c.id == id){

tr = 1;

}else{

fprintf(f2, "%d %s %d %d %d %d %d %d %s %s %d %s\n",

c.id, c.nom, c.heure, c.minute, c.jour, c.mois,

c.annee, c.duree, c.type, c.entraineur, c.nb_places, c.centre);

}

fclose(f);

fclose(f2);

remove(filename);

rename("tmp.txt", filename);

}

return tr;

}

cours chercher_cours(char *filename, int id)

{

 FILE *f = fopen(filename, "r");

 cours c;

 c.id = -1; // valeur par défaut (non trouvé)

if (f != NULL)

 {

while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",

&c.id, c.nom, &c.heure, &c.minute, &c.jour, &c.mois,

&c.annee, &c.duree, c.type, c.entraineur, &c.nb_places, c.centre) != EOF);
{

if (c.id == id){

return c;

}

fclose(f);

}
return c;

Il semble que votre code C implémente des opérations CRUD (ajouter, modifier, supprimer, chercher) pour gérer des cours stockés dans un fichier texte. Cependant, il y a quelques erreurs de syntaxe et de logique. Voici une version corrigée et améliorée de votre code avec des commentaires pour vous aider à comprendre :

          

#include <stdio.h>
#include <string.h>
#include "cours.h"

// Fonction pour ajouter un cours au fichier
int ajouter_cours(char *filename, cours c) {
    FILE *f = fopen(filename, "a");
    if (f == NULL)
        return 0;
    fprintf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
            c.id, c.nom, c.heure, c.minute, c.jour, c.mois, c.annee,
            c.duree, c.type, c.entraineur, c.nb_places, c.centre);
    fclose(f);
    return 1;
}

// Fonction pour modifier un cours existant
int modifier_cours(char *filename, int id, cours nouv) {
    cours c;
    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("tmp.txt", "w");
    int tr = 0;

    if (f != NULL && f2 != NULL) {
        while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                      &c.id, c.nom, &c.heure, &c.minute, &c.jour, &c.mois,
                      &c.annee, &c.duree, c.type, c.entraineur, &c.nb_places, c.centre) != EOF) {
            if (c.id == id) {
                // Écrire le nouveau cours à la place de l'ancien
                fprintf(f2, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                        nouv.id, nouv.nom, nouv.heure, nouv.minute, nouv.jour, nouv.mois,
                        nouv.annee, nouv.duree, nouv.type, nouv.entraineur, nouv.nb_places, nouv.centre);
                tr = 1;
            } else {
                // Écrire le cours existant
                fprintf(f2, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                        c.id, c.nom, c.heure, c.mminute, c.jour, c.mois,
                        c.annee, c.duree, c.type, c.entraineur, c.nb_places, c.centre);
            }
        }
        fclose(f);
        fclose(f2);
        remove(filename);
        rename("tmp.txt", filename);
    }
    return tr;
}

// Fonction pour supprimer un cours
int supprimer_cours(char *filename, int id) {
    cours c;
    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("tmp.txt", "w");
    int tr = 0;

    if (f != NULL && f2 != NULL) {
        while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                      &c.id, c.nom, &c.heure, &c.minute, &c.jour, &c.mois,
                      &c.annee, &c.duree, c.type, c.entraineur, &c.nb_places, c.centre) != EOF) {
            if (c.id == id) {
                tr = 1; // Cours trouvé et supprimé
            } else {
                // Écrire le cours dans le nouveau fichier
                fprintf(f2, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                        c.id, c.nom, c.heure, c.minute, c.jour, c.mois,
                        c.annee, c.duree, c.type, c.entraineur, c.nb_places, c.centre);
            }
        }
        fclose(f);
        fclose(f2);
        remove(filename);
        rename("tmp.txt", filename);
    }
    return tr;
}

// Fonction pour chercher un cours par ID
courset chercher_cours(char *filename, int id) {
    FILE *f = fopen(filename, "r");
    cours c;
    c.id = -1; // Indicateur de non trouvé

    if (f != NULL) {
        while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                      &c.id, c.nom, &c.heure, &c.minute, &c.jour, &c.mois,
                      &c.annee, &c.duree, c.type, c.entraineur, &c.nb_places, c.centre) != EOF) {
            if (c.id == id) {
                fclose(f);
                return c;
            }
        }
        fclose(f);
    }
    return c; // Retourne un cours avec id = -1 si non trouvé
}

      

Remarques importantes :

    Assurez-vous que la structure cours est bien définie dans "cours.h".
    Faites attention aux erreurs potentielles, notamment la gestion de fichiers et la lecture/écriture.
    La fonction chercher_cours retourne un cours avec id = -1 si pas trouvé.
    La correction inclut également la fermeture des fichiers au bon moment et la suppression des erreurs de syntaxe.

N'hésitez pas à me demander si vous souhaitez que je vous aide à écrire la structure cours ou à améliorer davantage votre code!
corriger moi ce code

Voici la version corrigée et améliorée de votre code, avec les principales erreurs syntaxiques et logiques corrigées, ainsi que des commentaires pour vous aider à comprendre :

          

#include <stdio.h>
#include <string.h>
#include "cours.h"

// Fonction pour ajouter un cours au fichier
int ajouter_cours(char *filename, cours c) {
    FILE *f = fopen(filename, "a");
    if (f == NULL)
        return 0;
    fprintf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
            c.id, c.nom, c.heure, c.minute, c.jour, c.mois, c.annee,
            c.duree, c.type, c.entraineur, c.nb_places, c.centre);
    fclose(f);
    return 1;
}

// Fonction pour modifier un cours existant
int modifier_cours(char *filename, int id, cours nouv) {
    cours c;
    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("tmp.txt", "w");
    int tr = 0;

    if (f != NULL && f2 != NULL) {
        while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                      &c.id, c.nom, &c.heure, &c.minute, &c.jour, &c.mois,
                      &c.annee, &c.duree, c.type, c.entraineur, &c.nb_places, c.centre) != EOF) {
            if (c.id == id) {
                // Écrire le nouveau cours à la place de l'ancien
                fprintf(f2, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                        nouv.id, nouv.nom, nouv.heure, nouv.minute, nouv.jour, nouv.mois,
                        nouv.annee, nouv.duree, nouv.type, nouv.entraineur, nouv.nb_places, nouv.centre);
                tr = 1;
            } else {
                // Écrire le cours existant
                fprintf(f2, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                        c.id, c.nom, c.heure, c.minute, c.jour, c.mois,
                        c.annee, c.duree, c.type, c.entraineur, c.nb_places, c.centre);
            }
        }
        fclose(f);
        fclose(f2);
        remove(filename);
        rename("tmp.txt", filename);
    }
    return tr;
}

// Fonction pour supprimer un cours
int supprimer_cours(char *filename, int id) {
    cours c;
    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("tmp.txt", "w");
    int tr = 0;

    if (f != NULL && f2 != NULL) {
        while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                      &c.id, c.nom, &c.heure, &c.minute, &c.jour, &c.mois,
                      &c.annee, &c.duree, c.type, c.entraineur, &c.nb_places, c.centre) != EOF) {
            if (c.id == id) {
                tr = 1; // Cours trouvé et supprimé
            } else {
                // Écrire le cours dans le nouveau fichier
                fprintf(f2, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                        c.id, c.nom, c.heure, c.minute, c.jour, c.mois,
                        c.annee, c.duree, c.type, c.entraineur, c.nb_places, c.centre);
            }
        }
        fclose(f);
        fclose(f2);
        remove(filename);
        rename("tmp.txt", filename);
    }
    return tr;
}

// Fonction pour rechercher un cours par ID
cours chercher_cours(char *filename, int id) {
    FILE *f = fopen(filename, "r");
    cours c;
    c.id = -1; // valeur par défaut (non trouvé)

    if (f != NULL) {
        while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                      &c.id, c.nom, &c.heure, &c.minute, &c.jour, &c.mois,
                      &c.annee, &c.duree, c.type, c.entraineur, &c.nb_places, c.centre) != EOF) {
            if (c.id == id) {
                fclose(f);
                return c;
            }
        }
        fclose(f);
    }
    // Si non trouvé, retourne un cours avec id = -1
    return c;
}

      

Points importants :

    Vérification que la structure cours est bien définie dans le fichier "cours.h".
    Assurez-vous que tous les champs (notamment c.nom, c.type, etc.) sont bien des chaînes de caractères (char[] ou char *).
    La gestion des fichiers est correcte, avec fermeture et suppression des fichiers temporaires.
    La fonction chercher_cours retourne un cours avec id = -1 si non trouvé.

Si vous souhaitez que je vous aide à définir la structure cours, je peux vous fournir un exemple.
sans commentaires

Voici votre code corrigé sans commentaires :

          

#include <stdio.h>
#include <string.h>
#include "cours.h"

int ajouter_cours(char *filename, cours c) {
    FILE *f = fopen(filename, "a");
    if (f == NULL)
        return 0;
    fprintf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
            c.id, c.nom, c.heure, c.minute, c.jour, c.mois, c.annee,
            c.duree, c.type, c.entraineur, c.nb_places, c.centre);
    fclose(f);
    return 1;
}

int modifier_cours(char *filename, int id, cours nouv) {
    cours c;
    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("tmp.txt", "w");
    int tr = 0;
    if (f != NULL && f2 != NULL) {
        while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                      &c.id, c.nom, &c.heure, &c.minute, &c.jour, &c.mois,
                      &c.annee, &c.duree, c.type, c.entraineur, &c.nb_places, c.centre) != EOF) {
            if (c.id == id) {
                fprintf(f2, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                        nouv.id, nouv.nom, nouv.heure, nouv.minute, nouv.jour, nouv.mois,
                        nouv.annee, nouv.duree, nouv.type, nouv.entraineur, nouv.nb_places, nouv.centre);
                tr = 1;
            } else {
                fprintf(f2, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                        c.id, c.nom, c.heure, c.minute, c.jour, c.mois,
                        c.annee, c.duree, c.type, c.entraineur, c.nb_places, c.centre);
            }
        }
        fclose(f);
        fclose(f2);
        remove(filename);
        rename("tmp.txt", filename);
    }
    return tr;
}

int supprimer_cours(char *filename, int id) {
    cours c;
    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("tmp.txt", "w");
    int tr = 0;
    if (f != NULL && f2 != NULL) {
        while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                      &c.id, c.nom, &c.heure, &c.minute, &c.jour, &c.mois,
                      &c.annee, &c.duree, c.type, c.entraineur, &c.nb_places, c.centre) != EOF) {
            if (c.id == id) {
                tr = 1;
            } else {
                fprintf(f2, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                        c.id, c.nom, c.heure, c.minute, c.jour, c.mois,
                        c.annee, c.duree, c.type, c.entraineur, c.nb_places, c.centre);
            }
        }
        fclose(f);
        fclose(f2);
        remove(filename);
        rename("tmp.txt", filename);
    }
    return tr;
}

cours chercher_cours(char *filename, int id) {
    FILE *f = fopen(filename, "r");
    cours c;
    c.id = -1;
    if (f != NULL) {
        while (fscanf(f, "%d %s %d %d %d %d %d %d %s %s %d %s\n",
                      &c.id, c.nom, &c.heure, &c.minute, &c.jour, &c.mois,
                      &c.annee, &c.duree, c.type, c.entraineur, &c.nb_places, c.centre) != EOF) {
            if (c.id == id) {
                fclose(f);
                return c;
            }
        }
        fclose(f);
    }
    return c;
}

      

code pour cette interface

Il semble que vous souhaitez un exemple de code pour une interface, mais vous n'avez pas fourni de détails spécifiques sur le type d'interface (console, graphique, web) ou sur les fonctionnalités attendues.

Pour vous aider efficacement, voici un exemple simple en C d'une interface en console pour gérer les cours avec les fonctions que vous avez déjà (ajouter, modifier, supprimer, rechercher). Si vous avez besoin d'une interface graphique ou autre, merci de préciser.
Exemple d'interface console en C

          

#include <stdio.h>
#include <stdlib.h>
#include "cours.h" // Assurez-vous que cette structure est bien définie

void menu() {
    printf("=== Gestion des Cours ===\n");
    printf("1. Ajouter un cours\n");
    printf("2. Modifier un cours\n");
    printf("3. Supprimer un cours\n");
    printf("4. Rechercher un cours\n");
    printf("5. Quitter\n");
    printf("Choisissez une option: ");
}

int main() {
    int choice, id;
    char filename[] = "cours.txt";

    while (1) {
        menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                cours c;
                printf("ID : ");
                scanf("%d", &c.id);
                printf("Nom : ");
                scanf("%s", c.nom);
                printf("Heure : ");
                scanf("%d", &c.heure);
                printf("Minute : ");
                scanf("%d", &c.minute);
                printf("Jour : ");
                scanf("%d", &c.jour);
                printf("Mois : ");
                scanf("%d", &c.mois);
                printf("Année : ");
                scanf("%d", &c.annee);
                printf("Durée : ");
                scanf("%d", &c.duree);
                printf("Type : ");
                scanf("%s", c.type);
                printf("Entraîneur : ");
                scanf("%s", c.entraineur);
                printf("Nombre de places : ");
                scanf("%d", &c.nb_places);
                printf("Centre : ");
                scanf("%s", c.centre);
                ajouter_cours(filename, c);
                printf("Cours ajouté.\n");
                break;
            }
            case 2: {
                printf("ID du cours à modifier : ");
                scanf("%d", &id);
                cours c = chercher_cours(filename, id);
                if (c.id == -1) {
                    printf("Cours non trouvé.\n");
                } else {
                    printf("Nouveau nom : ");
                    scanf("%s", c.nom);
                    printf("Nouv Heure : ");
                    scanf("%d", &c.heure);
                    printf("Nouv Minute : ");
                    scanf("%d", &c.minute);
                    printf("Nouv Jour : ");
                    scanf("%d", &c.jour);
                    printf("Nouv Mois : ");
                    scanf("%d", &c.mois);
                    printf("Nouv Année : ");
                    scanf("%d", &c.annee);
                    printf("Nouv Durée : ");
                    scanf("%d", &c.duree);
                    printf("Nouv Type : ");
                    scanf("%s", c.type);
                    printf("Nouv Entraîneur : ");
                    scanf("%s", c.entraineur);
                    printf("Nouv Nombre de places : ");
                    scanf("%d", &c.nb_places);
                    printf("Nouveau Centre : ");
                    scanf("%s", c.centre);
                    modifier_cours(filename, id, c);
                    printf("Cours modifié.\n");
                }
                break;
            }
            case 3: {
                printf("ID du cours à supprimer : ");
                scanf("%d", &id);
                if (supprimer_cours(filename, id))
                    printf("Cours supprimé.\n");
                else
                    printf("Cours non trouvé.\n");
                break;
            }
            case 4: {
                printf("ID du cours à rechercher : ");
                scanf("%d", &id);
                cours c = chercher_cours(filename, id);
                if (c.id != -1) {
                    printf("Cours trouvé : %d %s\n", c.id, c.nom);
                } else {
                    printf("Cours non trouvé.\n");
                }
                break;
            }
            case 5:
                exit(0);
            default:
                printf("Option invalide.\n");
        }
    }
    return 0;
}

      

Si vous souhaitez une interface graphique, web ou autre, merci de préciser votre besoin.
inscire a un cours

Voici un exemple simple de code en C pour permettre à un utilisateur de s'inscrire à un cours, en ajoutant une liste d'étudiants inscrits dans un fichier ou dans la structure. Je vais supposer que vous avez une structure etudiant et que vous souhaitez enregistrer l'inscription dans un fichier.
Exemple : Inscrire un étudiant à un cours

Supposons que vous avez une structure etudiant :

          

typedef struct {
    int id;            // ID de l'étudiant
    char nom[50];      // Nom de l'étudiant
    char prenom[50];   // Prénom
} etudiant;

      

Et que vous souhaitez enregistrer les inscriptions dans un fichier inscriptions.txt avec le format :

          

id_cours id_etudiant

      

Fonction pour inscrire un étudiant à un cours

          

#include <stdio.h>
#include <stdlib.h>

void inscrire_a_cours(int id_cours, int id_etudiant) {
    FILE *f = fopen("inscriptions.txt", "a");
    if (f == NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        return;
    }
    fprintf(f, "%d %d\n", id_cours, id_etudiant);
    fclose(f);
    printf("Inscription réussie à le cours %d pour l'étudiant %d.\n", id_cours, id_etudiant);
}

      

Exemple d'utilisation

          

int main() {
    int id_cours, id_etudiant;

    printf("Entrez l'ID du cours : ");
    scanf("%d", &id_cours);
    printf("Entrez l'ID de l'étudiant : ");
    scanf("%d", &id_etudiant);

    inscrire_a_cours(id_cours, id_etudiant);

    return 0;
}

      

Résumé :

    L'utilisateur entre l'ID du cours et de l'étudiant.
    La fonction inscrire_a_cours enregistre cette inscription dans un fichier.

Si vous souhaitez un système plus avancé (gestion des listes, vérification, etc.), n'hésitez pas à préciser.
S’inscrire a un cours :

typedef struct {

 char nom[50];

 char centre[50];

 char niveau[20];

int duree;

int places_restantes;

} Cours;

void enregistrerCoursDansFichier(Cours c, const char* nomFichier) {

 FILE* f = fopen(nomFichier, "a");

if (f != NULL) {

fprintf(f, "Nom: %s\nCentre: %s\nNiveau: %s\nDurée: %d\nPlaces restantes: 
%d\n\n",

c.nom, c.centre, c.niveau, c.duree, c.places_restantes);

fclose(f);

}

}

Cours creerCours(const char* nom, const char* centre, const char* niveau, int duree, 
int places) {

 Cours c;

 strcpy(c.nom, nom);

 strcpy(c.centre, centre);

 strcpy(c.niveau, niveau);

 c.duree = duree;

 c.places_restantes = places;

return c;

}

Exemple d

Voici un exemple complet pour permettre à un utilisateur de s'inscrire à un cours en utilisant votre structure Cours. Je vais ajouter une fonction pour gérer l'inscription, qui vérifiera s'il reste des places, puis décrémentera le nombre de places restantes et enregistrera l'inscription dans un fichier.
Code complet pour s'inscrire à un cours

          

#include <stdio.h>
#include <string.h>

typedef struct {
    char nom[50];
    char centre[50];
    char niveau[20];
    int duree;
    int places_restantes;
} Cours;

void enregistrerCoursDansFichier(Cours c, const char* nomFichier) {
    FILE* f = fopen(nomFichier, "a");
    if (f != NULL) {
        fprintf(f, "Nom: %s\nCentre: %s\nNiveau: %s\nDurée: %d\nPlaces restantes: %d\n\n",
                c.nom, c.centre, c.niveau, c.duree, c.places_restantes);
        fclose(f);
    } else {
        printf("Erreur lors de l'ouverture du fichier.\n");
    }
}

// Fonction pour créer un cours
Cours creerCours(const char* nom, const char* centre, const char* niveau, int duree, int places) {
    Cours c;
    strcpy(c.nom, nom);
    strcpy(c.centre, centre);
    strcpy(c.niveau, niveau);
    c.duree = duree;
    c.places_restantes = places;
    return c;
}

// Fonction pour inscrire un étudiant à un cours
void inscrireEtudiant(Cours* c, const char* nomEtudiant, const char* prenomEtudiant) {
    if (c->places_restantes > 0) {
        c->places_restantes--;

        // Enregistrer l'inscription (par exemple, dans un fichier "inscriptions.txt")
        FILE* f = fopen("inscriptions.txt", "a");
        if (f != NULL) {
            fprintf(f, "Etudiant: %s %s | Cours: %s\n", nomEtudiant, prenomEtudiant, c->nom);
            fclose(f);
            printf("Inscription réussie pour %s %s au cours %s.\n", nomEtudiant, prenomEtudiant, c->nom);
        } else {
            printf("Erreur lors de l'ouverture du fichier d'inscriptions.\n");
        }

        // Mettre à jour le fichier du cours si besoin
        // (par exemple, réécrire toutes les données ou gérer autrement)
        // Pour simplifier, on suppose que vous réécrivez le fichier après modification
        // enregistrerCoursDansFichier(*c, "cours.txt"); // Si vous souhaitez sauvegarder l'état
    } else {
        printf("Plus de places disponibles pour ce cours.\n");
    }
}

int main() {
    // Exemple de création d'un cours
    Cours monCours = creerCours("Yoga", "Centre Zen", "Débutant", 60, 3);

    // Enregistrer le cours dans un fichier
    enregistrerCoursDansFichier(monCours, "cours.txt");

    // Inscrire un étudiant
    char nomEtudiant[50], prenomEtudiant[50];

    printf("Entrez le nom de l'étudiant : ");
    scanf("%49s", nomEtudiant);
    printf("Entrez le prénom de l'étudiant : ");
    scanf("%49s", prenomEtudiant);

    inscrireEtudiant(&monCours, nomEtudiant, prenomEtudiant);

    // Afficher le nombre de places restantes après inscription
    printf("Places restantes : %d\n", monCours.places_restantes);

    return 0;
}

      

Résumé

    Vous créez un cours avec creerCours.
    Vous enregistrez le cours dans un fichier avec enregistrerCoursDansFichier.
    La fonction inscrireEtudiant vérifie s'il reste des places, inscrit l'étudiant, décrémente le nombre de places, et enregistre l'inscription dans un fichier.

Si vous souhaitez gérer plusieurs cours ou faire une gestion plus avancée, il faudra ajouter une liste ou une base de données, mais ce code vous donne une base pour l'inscription simple.
sans commentaires

Voici le code sans commentaires :

          

#include <stdio.h>
#include <string.h>

typedef struct {
    char nom[50];
    char centre[50];
    char niveau[20];
    int duree;
    int places_restantes;
} Cours;

void enregistrerCoursDansFichier(Cours c, const char* nomFichier) {
    FILE* f = fopen(nomFichier, "a");
    if (f != NULL) {
        fprintf(f, "Nom: %s\nCentre: %s\nNiveau: %s\nDurée: %d\nPlaces restantes: %d\n\n",
                c.nom, c.centre, c.niveau, c.duree, c.places_restantes);
        fclose(f);
    } else {
        printf("Erreur lors de l'ouverture du fichier.\n");
    }
}

Cours creerCours(const char* nom, const char* centre, const char* niveau, int duree, int places) {
    Cours c;
    strcpy(c.nom, nom);
    strcpy(c.centre, centre);
    strcpy(c.niveau, niveau);
    c.duree = duree;
    c.places_restantes = places;
    return c;
}

void inscrireEtudiant(Cours* c, const char* nomEtudiant, const char* prenomEtudiant) {
    if (c->places_restantes > 0) {
        c->places_restantes--;
        FILE* f = fopen("inscriptions.txt", "a");
        if (f != NULL) {
            fprintf(f, "Etudiant: %s %s | Cours: %s\n", nomEtudiant, prenomEtudiant, c->nom);
            fclose(f);
            printf("Inscription réussie pour %s %s au cours %s.\n", nomEtudiant, prenomEtudiant, c->nom);
        } else {
            printf("Erreur lors de l'ouverture du fichier d'inscriptions.\n");
        }
    } else {
        printf("Plus de places disponibles pour ce cours.\n");
    }
}

int main() {
    Cours monCours = creerCours("Yoga", "Centre Zen", "Débutant", 60, 3);
    enregistrerCoursDansFichier(monCours, "cours.txt");
    char nomEtudiant[50], prenomEtudiant[50];
    printf("Entrez le nom de l'étudiant : ");
    scanf("%49s", nomEtudiant);
    printf("Entrez le prénom de l'étudiant : ");
    scanf("%49s", prenomEtudiant);
    inscrireEtudiant(&monCours, nomEtudiant, prenomEtudiant);
    printf("Places restantes : %d\n", monCours.places_restantes);
    return 0;
}

      

inscrire un membre

Voici une version simplifiée pour inscrire un membre à un cours, sans commentaires :

          

#include <stdio.h>
#include <string.h>

typedef struct {
    char nom[50];
    char centre[50];
    char niveau[20];
    int duree;
    int places_restantes;
} Cours;

void enregistrerCoursDansFichier(Cours c, const char* nomFichier) {
    FILE* f = fopen(nomFichier, "a");
    if (f != NULL) {
        fprintf(f, "Nom: %s\nCentre: %s\nNiveau: %s\nDurée: %d\nPlaces restantes: %d\n\n",
                c.nom, c.centre, c.niveau, c.duree, c.places_restantes);
        fclose(f);
    }
}

Cours creerCours(const char* nom, const char* centre, const char* niveau, int duree, int places) {
    Cours c;
    strcpy(c.nom, nom);
    strcpy(c.centre, centre);
    strcpy(c.niveau, niveau);
    c.duree = duree;
    c.places_restantes = places;
    return c;
}

void inscrireMembre(Cours* c, const char* nomMembre, const char* prenomMembre) {
    if (c->places_restantes > 0) {
        c->places_restantes--;
        FILE* f = fopen("inscriptions.txt", "a");
        if (f != NULL) {
            fprintf(f, "Membre: %s %s | Cours: %s\n", nomMembre, prenomMembre, c->nom);
            fclose(f);
            printf("Inscription réussie pour %s %s au cours %s.\n", nomMembre, prenomMembre, c->nom);
        } else {
            printf("Erreur lors de l'ouverture du fichier d'inscriptions.\n");
        }
    } else {
        printf("Plus de places disponibles pour ce cours.\n");
    }
}

int main() {
    Cours monCours = creerCours("Yoga", "Centre Zen", "Débutant", 60, 3);
    enregistrerCoursDansFichier(monCours, "cours.txt");
    char nomMembre[50], prenomMembre[50];
    printf("Entrez le nom du membre : ");
    scanf("%49s", nomMembre);
    printf("Entrez le prénom du membre : ");
    scanf("%49s", prenomMembre);
    inscrireMembre(&monCours, nomMembre, prenomMembre);
    printf("Places restantes : %d\n", monCours.places_restantes);
    return 0;
}

      

inscription .h et inscription.c et main et menu

Voici une organisation simple avec un fichier header (inscription.h), un fichier source (inscription.c), un fichier pour le main.c et un menu pour gérer les inscriptions.

Fichier : inscription.h

          

#ifndef INSCRIPTION_H
#define INSCRIPTION_H

typedef struct {
    char nom[50];
    char centre[50];
    char niveau[20];
    int duree;
    int places_restantes;
} Cours;

void initialiserCours(Cours *c, const char *nom, const char *centre, const char *niveau, int duree, int places);
void enregistrerCours(Cours c, const char *nomFichier);
int inscrireMembre(Cours *c, const char *nomMembre, const char *prenomMembre);
void afficherMenu();

#endif

      

Fichier : inscription.c

          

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

      



          

#include <stdio.h>
#include "inscription.h"

int main() {
    Cours monCours;
    initialiserCours(&monCours, "Yoga", "Centre Zen", "Débutant", 60, 3);
    enregistrerCours(monCours, "cours.txt");

    int choix;
    char nomMembre[50], prenomMembre[50];

    while (1) {
        afficherMenu();
        scanf("%d", &choix);
        switch (choix) {
            case 1:
                printf("Entrez le nom du membre : ");
                scanf("%49s", nomMembre);
                printf("Entrez le prénom du membre : ");
                scanf("%49s", prenomMembre);
                if (inscrireMembre(&monCours, nomMembre, prenomMembre)) {
                    printf("Places restantes : %d\n", monCours.places_restantes);
                }
                break;
            case 2:
                printf("Au revoir!\n");
                return 0;
            default:
                printf("Choix invalide.\n");
        }
    }
}

      


          


      

Ensuite, exécute le programme pour gérer les inscriptions.
Deleting a Character
Are you sure you want to delete this character?
This action cannot be undone.
Error Icon

Freestar
