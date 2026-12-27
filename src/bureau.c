#include <stdlib.h>
#include <string.h>
#include "bureau.h"

enum { E_ID, E_MUNI, E_ECOLE, E_SALLE, E_CAPACITE, E_OBSERVATEURS, COLUMNS };

static void add_columns(GtkTreeView *tree)
{
    static const char *titles[COLUMNS] = {"ID", "Municipalite", "Ecole", "Salle", "Capacite", "Observateurs"};
    for (int i = 0; i < COLUMNS; i++) {
        GtkTreeViewColumn *column = gtk_tree_view_column_new_with_attributes(
            titles[i], gtk_cell_renderer_text_new(), "text", i, NULL);
        gtk_tree_view_column_set_expand(column, TRUE);
        gtk_tree_view_append_column(tree, column);
    }
}

static int matches(const bureau_vote *b, const char *filtre)
{
    return filtre == NULL || filtre[0] == '\0' || strstr(b->ID_bureau_vote, filtre) ||
           strstr(b->municipalite, filtre) || strstr(b->ecole, filtre);
}

int affiche_bureau(GtkWidget *treeview, const char *filtre, long *capacite)
{
    static bureau_vote stations[BUREAU_MAX];
    GtkTreeView *tree = GTK_TREE_VIEW(treeview);
    GtkListStore *store = gtk_list_store_new(COLUMNS, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                                             G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    GtkTreeIter iter;
    int count = bureau_list(BUREAU_FILE, stations, BUREAU_MAX);
    int shown = 0;
    long total = 0;

    if (gtk_tree_view_get_column(tree, 0) == NULL)
        add_columns(tree);

    for (int i = 0; i < count; i++) {
        bureau_vote *b = &stations[i];
        if (!matches(b, filtre))
            continue;
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter, E_ID, b->ID_bureau_vote, E_MUNI, b->municipalite,
                           E_ECOLE, b->ecole, E_SALLE, b->num_salle, E_CAPACITE, b->cap_bureau_vote,
                           E_OBSERVATEURS, b->observateur, -1);
        total += strtol(b->cap_bureau_vote, NULL, 10);
        shown++;
    }

    gtk_tree_view_set_model(tree, GTK_TREE_MODEL(store));
    g_object_unref(store);
    if (capacite != NULL)
        *capacite = total;
    return shown;
}
