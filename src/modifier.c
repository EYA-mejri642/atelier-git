#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "modifier.h"

int modifier_cours_dans_fichier(int id, const char *nom, int heure, int minute,
                                int jour, int mois, int annee, int duree,
                                const char *type, const char *entraineur,
                                int places, const char *centre) {
    FILE *f_original = fopen("cours.txt", "r");
    if (!f_original) return 0;
    
    FILE *f_temp = fopen("cours_temp.txt", "w");
    if (!f_temp) {
        fclose(f_original);
        return 0;
    }
    
    int trouve = 0;
    char ligne[500];
    
    while (fgets(ligne, sizeof(ligne), f_original)) {
        if (ligne[0] == '\0' || ligne[0] == '\n') continue;
        
        Cours cours;
        char *ptr = ligne;
        char *token;
        
        token = strtok(ptr, ";");
        if (!token) continue;
        cours.id = atoi(token);
        
        if (cours.id == id) {
            fprintf(f_temp, "%d;%s;%d:%d;%d/%d/%d;%d;%s;%s;%d;%s\n",
                    id, nom, heure, minute, jour, mois, annee,
                    duree, type, entraineur, places, centre);
            trouve = 1;
        } else {
            fputs(ligne, f_temp);
        }
    }
    
    fclose(f_original);
    fclose(f_temp);
    
    if (trouve) {
        remove("cours.txt");
        rename("cours_temp.txt", "cours.txt");
        return 1;
    } else {
        remove("cours_temp.txt");
        return 0;
    }
}

int cours_existe(int id) {
    FILE *f = fopen("cours.txt", "r");
    if (!f) return 0;
    
    char ligne[500];
    int trouve = 0;
    
    while (fgets(ligne, sizeof(ligne), f)) {
        if (ligne[0] == '\0' || ligne[0] == '\n') continue;
        
        char *token = strtok(ligne, ";");
        if (!token) continue;
        
        int cours_id = atoi(token);
        if (cours_id == id) {
            trouve = 1;
            break;
        }
    }
    
    fclose(f);
    return trouve;
}



