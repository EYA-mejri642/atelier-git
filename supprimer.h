
#ifndef SUPPRIMER_H
#define SUPPRIMER_H

#include <gtk/gtk.h>

typedef struct {
    GtkWidget *window;
    GtkWidget *entry_id_cours;
    GtkWidget *btn_supprimer;
    GtkWidget *btn_annuler;
    GtkWidget *btn_rechercher;
    GtkWidget *label_status;
} SupprWidgets;

void on_supprimer_bouton_clicked(GtkButton *button, gpointer user_data);
void on_annuler_bouton_clicked(GtkButton *button, gpointer user_data);
void on_recherche_supprime_clicked(GtkButton *button, gpointer user_data);

SupprWidgets* load_interface_supprimer(const gchar *filename);
void free_supprimer_widgets(SupprWidgets *widgets);

int supprimer_cours(char *filename, int id);

#endif

