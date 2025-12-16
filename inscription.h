#ifndef INSCRIPTION_H
#define INSCRIPTION_H

#include <gtk/gtk.h>

typedef struct {
    GtkWidget *window;
    GtkWidget *treeview_cours;
    GtkWidget *radio_debutant;
    GtkWidget *radio_intermediaire;
    GtkWidget *radio_avance;
    GtkWidget *btn_valider;
    GtkWidget *label_status;
} InscriptionWidgets;

GtkWidget* create_treeview_inscription();
void populate_treeview_inscription(GtkWidget *treeview);
void on_valider_ins_clicked(GtkButton *button, gpointer user_data);

#endif


