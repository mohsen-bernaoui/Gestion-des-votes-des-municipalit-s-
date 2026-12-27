/* Buttons of the four windows. Reading and writing the file is bureau_store.c's job. */
#include <gtk/gtk.h>
#include <string.h>

#include "callbacks.h"
#include "interface.h"
#include "support.h"
#include "bureau.h"

static GtkWidget *widget(GtkWidget *any, const char *name)
{
    return lookup_widget(any, name);
}

static const char *text_of(GtkWidget *any, const char *name)
{
    return gtk_entry_get_text(GTK_ENTRY(widget(any, name)));
}

static void tell(GtkWidget *any, GtkMessageType type, const char *message)
{
    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(gtk_widget_get_toplevel(any)),
                                               GTK_DIALOG_MODAL, type, GTK_BUTTONS_OK, "%s", message);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

/* Closes the window the button is in and opens another. */
static GtkWidget *go(GtkButton *button, GtkWidget *next)
{
    g_signal_connect(next, "delete-event", G_CALLBACK(gtk_main_quit), NULL);
    gtk_widget_show(next);
    gtk_widget_destroy(gtk_widget_get_toplevel(GTK_WIDGET(button)));
    return next;
}

static void refresh(GtkWidget *window, const char *filter)
{
    long capacity = 0;
    int count = affiche_bureau(widget(window, "treeview1"), filter, &capacity);
    char *title = g_strdup_printf("Bureaux de vote : %d, capacite totale %ld", count, capacity);
    gtk_window_set_title(GTK_WINDOW(gtk_widget_get_toplevel(window)), title);
    g_free(title);
}

static void open_list(GtkButton *button)
{
    refresh(go(button, create_fenetre_liste_bv()), NULL);
}

/* Reads the six inputs of the add or edit window into a station. */
static bureau_result read_form(GtkWidget *any, const char *const names[6], bureau_vote *b)
{
    char *fields[6] = {b->ID_bureau_vote, b->municipalite, b->ecole, b->num_salle,
                       b->cap_bureau_vote, b->observateur};
    bureau_result first = BUREAU_OK;

    for (int i = 0; i < 6; i++) {
        GtkWidget *input = widget(any, names[i]);
        char *chosen = GTK_IS_COMBO_BOX(input) ? gtk_combo_box_get_active_text(GTK_COMBO_BOX(input)) : NULL;
        const char *text = GTK_IS_COMBO_BOX(input) ? chosen : gtk_entry_get_text(GTK_ENTRY(input));
        bureau_result result = bureau_field(fields[i], text);
        g_free(chosen);
        if (first == BUREAU_OK)
            first = result;
    }
    return first;
}

static const char *const ADD_FORM[6] = {"ajout_id_bv", "combo_ajout_muni", "combo_ajout_ecole",
                                        "combo_ajout_salle", "ajout_cap_bv", "ajout_num_obs_bv"};
static const char *const EDIT_FORM[6] = {"modif_id_bv", "combo_modif_muni_bv", "combo_modif_ecole_bv",
                                         "combo_modif_salle_bv", "modif_cap_bv_modif", "modif_obs_bv"};

static void select_text(GtkWidget *combo, const char *wanted)
{
    GtkTreeModel *model = gtk_combo_box_get_model(GTK_COMBO_BOX(combo));
    GtkTreeIter iter;
    int index = 0;
    for (gboolean more = gtk_tree_model_get_iter_first(model, &iter); more;
         more = gtk_tree_model_iter_next(model, &iter), index++) {
        char *text = NULL;
        gtk_tree_model_get(model, &iter, 0, &text, -1);
        int found = g_strcmp0(text, wanted) == 0;
        g_free(text);
        if (found) {
            gtk_combo_box_set_active(GTK_COMBO_BOX(combo), index);
            return;
        }
    }
}

/* --- menu --- */

void on_retour_admin_clicked(GtkButton *button, gpointer user_data)
{
    gtk_main_quit();
}

void on_ajout_gestoin_clicked(GtkButton *button, gpointer user_data)
{
    go(button, create_fenetre_ajout_bv());
}

void on_liste_gestion_clicked(GtkButton *button, gpointer user_data)
{
    open_list(button);
}

/* --- add --- */

void on_ajout_bv_clicked(GtkButton *button, gpointer user_data)
{
    bureau_vote b;
    bureau_result result = read_form(GTK_WIDGET(button), ADD_FORM, &b);
    if (result == BUREAU_OK)
        result = bureau_add(BUREAU_FILE, &b);
    if (result != BUREAU_OK)
        tell(GTK_WIDGET(button), GTK_MESSAGE_ERROR, bureau_message(result));
    else
        open_list(button);
}

void on_retour_to_gestion_from_ajout_clicked(GtkButton *button, gpointer user_data)
{
    go(button, create_fenetre_gestion());
}

void on_liste_to_liste_from_ajout_clicked(GtkButton *button, gpointer user_data)
{
    open_list(button);
}

/* --- list --- */

void on_treeview1_row_activated(GtkTreeView *treeview, GtkTreePath *path,
                                GtkTreeViewColumn *column, gpointer user_data)
{
    GtkTreeModel *model = gtk_tree_view_get_model(treeview);
    GtkTreeIter iter;
    char *id = NULL;
    if (!gtk_tree_model_get_iter(model, &iter, path))
        return;
    gtk_tree_model_get(model, &iter, 0, &id, -1);
    gtk_entry_set_text(GTK_ENTRY(widget(GTK_WIDGET(treeview), "choix_id_bv")), id);
    g_free(id);
}

void on_recherche_bv_liste_clicked(GtkButton *button, gpointer user_data)
{
    const char *wanted = text_of(GTK_WIDGET(button), "choix_id_bv");
    long capacity;
    if (affiche_bureau(widget(GTK_WIDGET(button), "treeview1"), wanted, &capacity) == 0)
        tell(GTK_WIDGET(button), GTK_MESSAGE_INFO, "Aucun bureau de vote ne correspond.");
}

void on_sup_bv_clicked(GtkButton *button, gpointer user_data)
{
    char *id = g_strdup(text_of(GTK_WIDGET(button), "choix_id_bv"));
    bureau_result result = BUREAU_UNKNOWN;

    if (bureau_find(BUREAU_FILE, id, NULL) == BUREAU_OK) {
        GtkWidget *ask = gtk_message_dialog_new(
            GTK_WINDOW(gtk_widget_get_toplevel(GTK_WIDGET(button))), GTK_DIALOG_MODAL,
            GTK_MESSAGE_QUESTION, GTK_BUTTONS_YES_NO, "Supprimer le bureau de vote %s ?", id);
        int answer = gtk_dialog_run(GTK_DIALOG(ask));
        gtk_widget_destroy(ask);
        if (answer != GTK_RESPONSE_YES) {
            g_free(id);
            return;
        }
        result = bureau_remove(BUREAU_FILE, id);
    }
    g_free(id);

    if (result != BUREAU_OK)
        tell(GTK_WIDGET(button), GTK_MESSAGE_ERROR, bureau_message(result));
    else
        refresh(GTK_WIDGET(button), NULL);
}

void on_actualiser_clicked(GtkButton *button, gpointer user_data)
{
    gtk_entry_set_text(GTK_ENTRY(widget(GTK_WIDGET(button), "choix_id_bv")), "");
    refresh(GTK_WIDGET(button), NULL);
}

void on_modif_bv_to_modif_clicked(GtkButton *button, gpointer user_data)
{
    bureau_vote b;
    int known = bureau_find(BUREAU_FILE, text_of(GTK_WIDGET(button), "choix_id_bv"), &b) == BUREAU_OK;
    GtkWidget *form = go(button, create_fenetre_modfi_bv());
    if (!known)
        return;
    gtk_entry_set_text(GTK_ENTRY(widget(form, "modif_id_bv")), b.ID_bureau_vote);
    select_text(widget(form, "combo_modif_muni_bv"), b.municipalite);
    select_text(widget(form, "combo_modif_ecole_bv"), b.ecole);
    select_text(widget(form, "combo_modif_salle_bv"), b.num_salle);
    gtk_entry_set_text(GTK_ENTRY(widget(form, "modif_cap_bv_modif")), b.cap_bureau_vote);
    gtk_entry_set_text(GTK_ENTRY(widget(form, "modif_obs_bv")), b.observateur);
}

void on_ajout_from_liste_ajout_clicked(GtkButton *button, gpointer user_data)
{
    go(button, create_fenetre_ajout_bv());
}

void on_retour_from_liste_to_gestion_clicked(GtkButton *button, gpointer user_data)
{
    go(button, create_fenetre_gestion());
}

/* --- edit --- */

void on_modif_bv_clicked(GtkButton *button, gpointer user_data)
{
    bureau_vote b;
    bureau_result result = read_form(GTK_WIDGET(button), EDIT_FORM, &b);
    if (result == BUREAU_OK)
        result = bureau_update(BUREAU_FILE, b.ID_bureau_vote, &b);
    if (result != BUREAU_OK)
        tell(GTK_WIDGET(button), GTK_MESSAGE_ERROR, bureau_message(result));
    else
        open_list(button);
}

void on_retour_from_modif_to_liste_clicked(GtkButton *button, gpointer user_data)
{
    open_list(button);
}

void on_aff_from_modif_to_liste_clicked(GtkButton *button, gpointer user_data)
{
    open_list(button);
}

void on_retour_erreur_bv_clicked(GtkButton *button, gpointer user_data)
{
    gtk_widget_destroy(gtk_widget_get_toplevel(GTK_WIDGET(button)));
}
