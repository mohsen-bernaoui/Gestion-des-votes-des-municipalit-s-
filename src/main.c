#include <gtk/gtk.h>

#include "interface.h"
#include "support.h"

int main(int argc, char *argv[])
{
    gtk_set_locale();
    gtk_init(&argc, &argv);

    GtkWidget *menu = create_fenetre_gestion();
    g_signal_connect(menu, "delete-event", G_CALLBACK(gtk_main_quit), NULL);
    gtk_widget_show(menu);

    gtk_main();
    return 0;
}
