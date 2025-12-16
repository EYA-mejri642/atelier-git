#ifndef CALLBACKS_H
#define CALLBACKS_H

#include <gtk/gtk.h>
#include "cours.h"

void on_enregister_clicked(GtkWidget *button, gpointer user_data);
void on_btn_recherche_modif_clicked(GtkButton *button, gpointer user_data);
void on_btn_modification_clicked(GtkButton *button, gpointer user_data);
void on_supprimer_bouton_clicked(GtkButton *button, gpointer user_data);
void on_annuler_bouton_clicked(GtkButton *button, gpointer user_data);
void on_recherche_supprime_clicked(GtkButton *button, gpointer user_data);
void on_valider_ins_clicked(GtkButton *button, gpointer user_data);



#endif
