#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "callbacks.h"
#include "cours.h"
#include "interface.h"
#include "support.h"

void on_button_ajouter_clicked(GtkWidget *button, gpointer user_data)
{
GtkWidget *parent = gtk_widget_get_toplevel(GTK_WIDGET(button));
GtkWidget *id_cours = lookup_widget(parent, "id_cours");
GtkWidget *nom_cours = lookup_widget(parent, "nom_cours");
GtkWidget *heure = lookup_widget(parent, "heure");
GtkWidget *minutes_cours = lookup_widget(parent, "minutes_cours");
GtkWidget *jour_cours = lookup_widget(parent, "jour_cours");
GtkWidget *mois_cours = lookup_widget(parent, "mois_cours");
GtkWidget *annee_cours = lookup_widget(parent, "annee_cours");
GtkWidget *duree_cours = lookup_widget(parent, "duree_cours");
GtkWidget *type_cours = lookup_widget(parent, "type_cours");
GtkWidget *nom_entraineur = lookup_widget(parent, "nom_entraineur");
GtkWidget *nbre_places = lookup_widget(parent, "nbre_places");
GtkWidget *centre_cours = lookup_widget(parent, "centre_cours");
GtkWidget *afficher_ajout = lookup_widget(parent, "afficher_ajout");


    cours c;

    c.id = atoi(gtk_entry_get_text(GTK_ENTRY(id_cours)));
    strcpy(c.nom, gtk_entry_get_text(GTK_ENTRY(nom_cours)));

    c.h = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(heure));
    c.m = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(minutes_cours));
    c.jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(jour_cours));
    c.mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(mois_cours));
    c.annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(annee_cours));

    c.duree = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(duree_cours));


// Récupérer le texte de la catégorie
const char *categorie_text = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(type_cours));
strcpy(c.categorie, categorie_text);
g_free((gpointer)categorie_text);

// Récupérer le texte du coach
const char *coach_text = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(nom_entraineur));
strcpy(c.coach, coach_text);
g_free((gpointer)coach_text);


    c.places = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(nbre_places));

    strcpy(c.lieu, gtk_combo_box_get_active_text(GTK_COMBO_BOX(centre_cours)));

    if (ajouter_cours("cours.txt", c))
        gtk_label_set_text(GTK_LABEL(afficher_ajout), "Ajout du cours avec succès ✔");
    else
        gtk_label_set_text(GTK_LABEL(afficher_ajout), "Erreur lors de l'ajout ❌");
}

