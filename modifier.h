#ifndef MODIFIER_H
#define MODIFIER_H

#include <gtk/gtk.h>
#include "cours.h"

typedef struct {
    GtkWidget *id_modif;
    GtkWidget *nom_cours_modif;
    GtkWidget *nov_id;
    GtkWidget *heure_modif;
    GtkWidget *minutes_modif;
    GtkWidget *jour_modif;
    GtkWidget *mois_modif;
    GtkWidget *annee_modif;
    GtkWidget *duree_modif;
    GtkWidget *nbre_places_modif;
    GtkWidget *type_modif;
    GtkWidget *entraineur_modif;
    GtkWidget *btn_recherche_modif;
    GtkWidget *btn_modification;
} ModifCoursWidgets;

void on_btn_recherche_modif_clicked(GtkButton *button, gpointer user_data);
void on_btn_modification_clicked(GtkButton *button, gpointer user_data);
ModifCoursWidgets* load_interface_modif(const gchar *filename);
void free_modif_widgets(ModifCoursWidgets *widgets);

#endif

