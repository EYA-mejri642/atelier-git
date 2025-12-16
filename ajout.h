#ifndef AJOUT_H
#define AJOUT_H

#include <gtk/gtk.h>

typedef struct {
    GtkWidget *window;
    GtkWidget *btn_enregistrer;
    GtkWidget *spin_id_cours;
    GtkWidget *entry_nom_cours;
    GtkWidget *spin_heure_heures;
    GtkWidget *spin_heure_minutes;
    GtkWidget *spin_date_jour;
    GtkWidget *spin_date_mois;
    GtkWidget *spin_date_annee;
    GtkWidget *spin_duree;
    GtkWidget *spin_nombre_places;
    GtkWidget *combo_type_cours;
    GtkWidget *combo_nom_entraineur;
    GtkWidget *combo_centre_cours;
} AjoutWidgets;

void on_enregistrer_clicked(GtkButton *button, gpointer user_data);
void init_combobox(GtkComboBox *combo, const gchar **items, gint n_items);
void configurer_spinbuttons(AjoutWidgets *widgets);
AjoutWidgets* load_interface_ajout(const gchar *filename);
void free_ajout_widgets(AjoutWidgets *widgets);

#endif

