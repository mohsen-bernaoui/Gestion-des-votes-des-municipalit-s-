/* The GTK side: shows the stations in the list window. */
#include <gtk/gtk.h>
#include "bureau_store.h"

#define BUREAU_FILE "bureau.txt"

/* Fills the table with every station, or only those matching filter (part of an id,
   municipality or school). Returns how many are shown and their total capacity. */
int affiche_bureau(GtkWidget *treeview, const char *filtre, long *capacite);
