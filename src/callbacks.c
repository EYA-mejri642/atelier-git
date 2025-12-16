#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "callbacks.h"
#include "cours.h"
#include "interface.h"
#include "support.h"
#include "modifier.h"
#include "supprimer.h"
#include "inscription.h"


void on_enregister_clicked(GtkWidget *button, gpointer user_data)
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

void on_rechercher_id_modif_clicked(GtkButton *button, gpointer user_data)
{
    ModifCoursWidgets *w = (ModifCoursWidgets *)user_data;
    int id = atoi(gtk_entry_get_text(GTK_ENTRY(w->id_modif)));

    cours c = chercher_cours("cours.txt", id);

    if (c.id == -1)
        return;

    gtk_entry_set_text(GTK_ENTRY(w->nov_id), "");
    gtk_entry_set_text(GTK_ENTRY(w->nom_cours_modif), c.nom);

    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->heure_modif), c.h);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->minutes_modif), c.m);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->jour_modif), c.jour);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->mois_modif), c.mois);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->annee_modif), c.annee);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->duree_modif), c.duree);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->nbre_places_modif), c.places);
}

void on_modification_clicked(GtkButton *button, gpointer user_data)
{
    ModifCoursWidgets *w = (ModifCoursWidgets *)user_data;
    cours nouv;

    int ancien_id = atoi(gtk_entry_get_text(GTK_ENTRY(w->id_modif)));

    nouv.id = atoi(gtk_entry_get_text(GTK_ENTRY(w->nov_id)));
    strcpy(nouv.nom, gtk_entry_get_text(GTK_ENTRY(w->nom_cours_modif)));

    nouv.h = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->heure_modif));
    nouv.m = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->minutes_modif));
    nouv.jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->jour_modif));
    nouv.mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->mois_modif));
    nouv.annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->annee_modif));
    nouv.duree = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->duree_modif));
    nouv.places = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->nbre_places_modif));

    strcpy(nouv.categorie,
           gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(w->type_modif)));

    strcpy(nouv.coach,
           gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(w->entraineur_modif)));

    strcpy(nouv.lieu, "Centre");

    modifier_cours("cours.txt", ancien_id, nouv);
}

void on_supprimer_bouton_clicked(GtkButton *button, gpointer user_data)
{
    SupprWidgets *w = (SupprWidgets *)user_data;

    int id = atoi(gtk_entry_get_text(GTK_ENTRY(w->entry_id_cours)));

    if (supprimer_cours("cours.txt", id))
        gtk_label_set_text(GTK_LABEL(w->label_status), "Cours supprimé !");
    else
        gtk_label_set_text(GTK_LABEL(w->label_status), "Cours introuvable !");
}

void on_annuler_bouton_clicked(GtkButton *button, gpointer user_data)
{
    SupprWidgets *w = (SupprWidgets *)user_data;

    gtk_entry_set_text(GTK_ENTRY(w->entry_id_cours), "");
    gtk_label_set_text(GTK_LABEL(w->label_status), "");
}

void on_recherche_supprime_clicked(GtkButton *button, gpointer user_data)
{
    SupprWidgets *w = (SupprWidgets *)user_data;

    int id = atoi(gtk_entry_get_text(GTK_ENTRY(w->entry_id_cours)));

    cours c = chercher_cours("cours.txt", id);

    if (c.id == -1)
        gtk_label_set_text(GTK_LABEL(w->label_status), "Cours introuvable !");
    else
        gtk_label_set_text(GTK_LABEL(w->label_status), "Cours trouvé !");
}


void on_valider_ins_clicked(GtkButton *button, gpointer user_data)
{
    InscriptionWidgets *w = (InscriptionWidgets *)user_data;

    GtkTreeSelection *selection;
    GtkTreeModel *model;
    GtkTreeIter iter;

    selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(w->treeview_cours));

    if (!gtk_tree_selection_get_selected(selection, &model, &iter)) {
        gtk_label_set_text(GTK_LABEL(w->label_status), "Choisissez un cours");
        return;
    }

    gchar *cours, *type, *date, *heure;
    gint duree;

    gtk_tree_model_get(model, &iter,
                       0, &cours,
                       1, &type,
                       2, &date,
                       3, &heure,
                       4, &duree,
                       -1);

    const gchar *niveau = "Débutant";

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(w->radio_intermediaire)))
        niveau = "Intermédiaire";
    else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(w->radio_avance)))
        niveau = "Avancé";

    FILE *f = fopen("inscriptions.txt", "a");
    if (f != NULL) {
        fprintf(f, "%s;%s;%s;%s;%d;%s\n",
                cours, type, date, heure, duree, niveau);
        fclose(f);
    }

    gtk_label_set_text(GTK_LABEL(w->label_status), "Inscription validée");

    g_free(cours);
    g_free(type);
    g_free(date);
    g_free(heure);
}


