#include "inscription.h"
#include "cours.h" 
#include <stdio.h>

GtkWidget* create_treeview_inscription() {
    GtkWidget *treeview;
    GtkListStore *store;
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;

    treeview = gtk_tree_view_new();
    store = gtk_list_store_new(5, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Nom", renderer, "text", 0, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Type", renderer, "text", 1, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Heure", renderer, "text", 2, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Date", renderer, "text", 3, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Durée", renderer, "text", 4, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    return treeview;
}

void populate_treeview_inscription(GtkWidget *treeview) {
    GtkListStore *store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(treeview)));
    GtkTreeIter iter;
    cours c;
    FILE *f = fopen("data/cours.txt", "r");
    if (!f) return;

    while (fscanf(f, "%d %s %s %s %s %d\n", &c.id, c.nom, c.type, c.heure, c.date, &c.duree) != EOF) {
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
                           0, c.nom,
                           1, c.type,
                           2, c.heure,
                           3, c.date,
                           4, c.duree,
                           -1);
    }
    fclose(f);
}

void on_valider_ins_clicked(GtkButton *button, gpointer user_data) {
    InscriptionWidgets *w = (InscriptionWidgets *)user_data;

    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(w->treeview_cours));
    GtkTreeModel *model;
    GtkTreeIter iter;

    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        gchar *nom_cours, *type_cours, *heure, *date;
        gint duree;

        gtk_tree_model_get(model, &iter,
                           0, &nom_cours,
                           1, &type_cours,
                           2, &heure,
                           3, &date,
                           4, &duree,
                           -1);

        const char *niveau;
        if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(w->radio_debutant)))
            niveau = "Débutant";
        else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(w->radio_intermediaire)))
            niveau = "Intermédiaire";
        else
            niveau = "Avancé";

        FILE *f = fopen("data/inscriptions.txt", "a");
        if (f) {
            fprintf(f, "%s %s %s %s %d %s\n", nom_cours, type_cours, heure, date, duree, niveau);
            fclose(f);
        }

        g_print("Inscription réussie : %s (%s)\n", nom_cours, niveau);

        g_free(nom_cours); g_free(type_cours); g_free(heure); g_free(date);
    } else {
        g_print("Aucun cours sélectionné !\n");
    }
}

void remplir_treeview_cours(GtkWidget *treeview)
{
    GtkListStore *store;
    GtkTreeIter iter;

    store = gtk_list_store_new(5,
                               G_TYPE_STRING,
                               G_TYPE_STRING,
                               G_TYPE_STRING,
                               G_TYPE_STRING,
                               G_TYPE_INT);

    FILE *f = fopen("cours.txt", "r");
    if (f == NULL) return;

    char cours[50], type[50], date[20], heure[20];
    int duree;

    while (fscanf(f, "%[^;];%[^;];%[^;];%[^;];%d\n",
                  cours, type, date, heure, &duree) != EOF) {
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
                           0, cours,
                           1, type,
                           2, date,
                           3, heure,
                           4, duree,
                           -1);
    }

    fclose(f);
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);
}

