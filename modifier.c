#include "modifier.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void on_btn_recherche_modif_clicked(GtkButton *button, gpointer user_data)
{
    ModifCoursWidgets *w = (ModifCoursWidgets *)user_data;
    cours c;
    int id = atoi(gtk_entry_get_text(GTK_ENTRY(w->id_modif)));

    c = chercher_cours("cours.txt", id);
    if (c.id == -1) {
        gtk_entry_set_text(GTK_ENTRY(w->nom_cours_modif), "");
        gtk_entry_set_text(GTK_ENTRY(w->nov_id), "");
        return;
    }

    gtk_entry_set_text(GTK_ENTRY(w->nom_cours_modif), c.nom);
    char buf[10];
    sprintf(buf, "%d", c.id);
    gtk_entry_set_text(GTK_ENTRY(w->nov_id), buf);

    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->heure_modif), c.h);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->minutes_modif), c.m);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->jour_modif), c.jour);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->mois_modif), c.mois);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->annee_modif), c.annee);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->duree_modif), c.duree);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(w->nbre_places_modif), c.places);
}

void on_btn_modification_clicked(GtkButton *button, gpointer user_data)
{
    ModifCoursWidgets *w = (ModifCoursWidgets *)user_data;
    cours c;
    int ancien_id = atoi(gtk_entry_get_text(GTK_ENTRY(w->id_modif)));

    c.id = atoi(gtk_entry_get_text(GTK_ENTRY(w->nov_id)));
    strcpy(c.nom, gtk_entry_get_text(GTK_ENTRY(w->nom_cours_modif)));

    c.h = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->heure_modif));
    c.m = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->minutes_modif));
    c.jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->jour_modif));
    c.mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->mois_modif));
    c.annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->annee_modif));
    c.duree = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->duree_modif));
    c.places = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w->nbre_places_modif));

    const char *type_text = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(w->type_modif));
    strcpy(c.categorie, type_text ? type_text : "");
    g_free((gpointer)type_text);

    const char *coach_text = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(w->entraineur_modif));
    strcpy(c.coach, coach_text ? coach_text : "");
    g_free((gpointer)coach_text);

    if (modifier_cours("cours.txt", ancien_id, c))
        printf("Modification réussie\n");
    else
        printf("Erreur lors de la modification\n");
}

ModifCoursWidgets* load_interface_modif(const gchar *filename)
{
    GtkBuilder *builder;
    ModifCoursWidgets *w = g_slice_new(ModifCoursWidgets);
    GError *error = NULL;

    builder = gtk_builder_new();
    if (!gtk_builder_add_from_file(builder, filename, &error)) {
        g_critical("Erreur chargement interface: %s", error->message);
        g_error_free(error);
        return NULL;
    }

    w->id_modif = GTK_WIDGET(gtk_builder_get_object(builder, "id_modif"));
    w->nom_cours_modif = GTK_WIDGET(gtk_builder_get_object(builder, "nom_cours_modif"));
    w->nov_id = GTK_WIDGET(gtk_builder_get_object(builder, "nov_id"));
    w->heure_modif = GTK_WIDGET(gtk_builder_get_object(builder, "heure_modif"));
    w->minutes_modif = GTK_WIDGET(gtk_builder_get_object(builder, "minutes_modif"));
    w->jour_modif = GTK_WIDGET(gtk_builder_get_object(builder, "jour_modif"));
    w->mois_modif = GTK_WIDGET(gtk_builder_get_object(builder, "mois_modif"));
    w->annee_modif = GTK_WIDGET(gtk_builder_get_object(builder, "annee_modif"));
    w->duree_modif = GTK_WIDGET(gtk_builder_get_object(builder, "duree_modif"));
    w->nbre_places_modif = GTK_WIDGET(gtk_builder_get_object(builder, "nbre_places_modif"));
    w->type_modif = GTK_WIDGET(gtk_builder_get_object(builder, "type_modif"));
    w->entraineur_modif = GTK_WIDGET(gtk_builder_get_object(builder, "entraineur_modif"));
    w->btn_recherche_modif = GTK_WIDGET(gtk_builder_get_object(builder, "btn_recherche_modif"));
    w->btn_modification = GTK_WIDGET(gtk_builder_get_object(builder, "btn_modification"));

    g_signal_connect(w->btn_recherche_modif, "clicked", G_CALLBACK(on_btn_recherche_modif_clicked), w);
    g_signal_connect(w->btn_modification, "clicked", G_CALLBACK(on_btn_modification_clicked), w);

    g_object_unref(builder);
    return w;
}

void free_modif_widgets(ModifCoursWidgets *widgets)
{
    g_slice_free(ModifCoursWidgets, widgets);
}

