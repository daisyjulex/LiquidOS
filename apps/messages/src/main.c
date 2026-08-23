#include <gtk/gtk.h>
#include <adwaita.h>
#include "application.h"

int main(int argc, char **argv) {
    g_autoptr(AdwApplication) app = liquid_messages_application_new();
    return g_application_run(G_APPLICATION(app), argc, argv);
}