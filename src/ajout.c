#include "ajout.h"
#include <stdio.h>

void on_enregistrer_clicked(GtkButton *button, gpointer user_data) {
    AjoutWidgets *widgets = (AjoutWidgets *)user_data;
   
    gint id_cours = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(widgets->spin_id_cours));
    const gchar *nom_cours = gtk_entry_get_text(GTK_ENTRY(widgets->entry_nom_cours));
    gint heure_heures = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(widgets->spin_heure_heures));
    gint heure_minutes = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(widgets->spin_heure_minutes));
    gint date_jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(widgets->spin_date_jour));
    gint date_mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(widgets->spin_date_mois));
    gint date_annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(widgets->spin_date_annee));
    gint duree = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(widgets->spin_duree));
    gint nombre_places = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(widgets->spin_nombre_places));
    
    gchar *type_cours = gtk_combo_box_get_active_text(GTK_COMBO_BOX(widgets->combo_type_cours));
    gchar *nom_entraineur = gtk_combo_box_get_active_text(GTK_COMBO_BOX(widgets->combo_nom_entraineur));
    gchar *centre_cours = gtk_combo_box_get_active_text(GTK_COMBO_BOX(widgets->combo_centre_cours));
    
    printf("Cours enregistré: ID=%d, Nom=%s, Heure=%02d:%02d, Date=%02d/%02d/%d, Durée=%d, Type=%s, Entraineur=%s, Places=%d, Centre=%s\n",
           id_cours, nom_cours, heure_heures, heure_minutes, date_jour, date_mois, date_annee, 
           duree, type_cours ? type_cours : "N/A", nom_entraineur ? nom_entraineur : "N/A", 
           nombre_places, centre_cours ? centre_cours : "N/A");
    
    if (type_cours) g_free(type_cours);
    if (nom_entraineur) g_free(nom_entraineur);
    if (centre_cours) g_free(centre_cours);
    
    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(widgets->window),
                                              GTK_DIALOG_DESTROY_WITH_PARENT,
                                              GTK_MESSAGE_INFO,
                                              GTK_BUTTONS_OK,
                                              "Cours enregistré avec succès!");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

void init_combobox(GtkComboBox *combo, const gchar **items, gint n_items) {
    GtkListStore *store;
    GtkCellRenderer *renderer;
    gint i;
    
    store = gtk_list_store_new(1, G_TYPE_STRING);
    
    for (i = 0; i < n_items; i++) {
        GtkTreeIter iter;
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter, 0, items[i], -1);
    }
    
    gtk_combo_box_set_model(combo, GTK_TREE_MODEL(store));
    renderer = gtk_cell_renderer_text_new();
    gtk_cell_layout_pack_start(GTK_CELL_LAYOUT(combo), renderer, TRUE);
    gtk_cell_layout_add_attribute(GTK_CELL_LAYOUT(combo), renderer, "text", 0);
    
    g_object_unref(store);
}

void configurer_spinbuttons(AjoutWidgets *widgets) {
    gtk_spin_button_set_range(GTK_SPIN_BUTTON(widgets->spin_id_cours), 1, 9999);
    gtk_spin_button_set_range(GTK_SPIN_BUTTON(widgets->spin_heure_heures), 0, 23);
    gtk_spin_button_set_range(GTK_SPIN_BUTTON(widgets->spin_heure_minutes), 0, 59);
    gtk_spin_button_set_range(GTK_SPIN_BUTTON(widgets->spin_date_jour), 1, 31);
    gtk_spin_button_set_range(GTK_SPIN_BUTTON(widgets->spin_date_mois), 1, 12);
    gtk_spin_button_set_range(GTK_SPIN_BUTTON(widgets->spin_date_annee), 2024, 2030);
    gtk_spin_button_set_range(GTK_SPIN_BUTTON(widgets->spin_duree), 15, 180);
    gtk_spin_button_set_range(GTK_SPIN_BUTTON(widgets->spin_nombre_places), 1, 100);
    
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(widgets->spin_heure_heures), 9);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(widgets->spin_heure_minutes), 0);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(widgets->spin_date_jour), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(widgets->spin_date_mois), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(widgets->spin_date_annee), 2024);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(widgets->spin_duree), 60);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(widgets->spin_nombre_places), 20);
}

AjoutWidgets* load_interface_ajout(const gchar *filename) {
    GtkBuilder *builder;
    AjoutWidgets *widgets = g_slice_new(AjoutWidgets);
    GError *error = NULL;
    
    builder = gtk_builder_new();
    
    if (!gtk_builder_add_from_file(builder, filename, &error)) {
        g_critical("Erreur chargement interface: %s", error->message);
        g_error_free(error);
        return NULL;
    }
    
    widgets->window = GTK_WIDGET(gtk_builder_get_object(builder, "espace_administratif"));
    widgets->btn_enregistrer = GTK_WIDGET(gtk_builder_get_object(builder, "btn_enregistrer"));
    widgets->spin_id_cours = GTK_WIDGET(gtk_builder_get_object(builder, "spin_id_cours"));
    widgets->spin_heure_heures = GTK_WIDGET(gtk_builder_get_object(builder, "spin_heure_heures"));
    widgets->spin_heure_minutes = GTK_WIDGET(gtk_builder_get_object(builder, "spin_heure_minutes"));
    widgets->spin_date_jour = GTK_WIDGET(gtk_builder_get_object(builder, "spin_date_jour"));
    widgets->spin_date_mois = GTK_WIDGET(gtk_builder_get_object(builder, "spin_date_mois"));
    widgets->spin_date_annee = GTK_WIDGET(gtk_builder_get_object(builder, "spin_date_annee"));
    widgets->spin_duree = GTK_WIDGET(gtk_builder_get_object(builder, "spin_duree"));
    widgets->spin_nombre_places = GTK_WIDGET(gtk_builder_get_object(builder, "spin_nombre_places"));
    widgets->combo_type_cours = GTK_WIDGET(gtk_builder_get_object(builder, "combo_type_cours"));
    widgets->combo_nom_entraineur = GTK_WIDGET(gtk_builder_get_object(builder, "combo_nom_entraineur"));
    widgets->combo_centre_cours = GTK_WIDGET(gtk_builder_get_object(builder, "combo_centre_cours"));
    widgets->entry_nom_cours = GTK_WIDGET(gtk_builder_get_object(builder, "entry_nom_cours"));
    
    g_signal_connect(widgets->btn_enregistrer, "clicked", G_CALLBACK(on_enregistrer_clicked), widgets);
    
    g_object_unref(builder);
    
    return widgets;
}

void free_ajout_widgets(AjoutWidgets *widgets) {
    g_slice_free(AjoutWidgets, widgets);
}
