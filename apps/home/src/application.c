#include "application.h"
#include "window.h"

struct _LiquidHomeApplication {
    AdwApplication parent;
};

G_DEFINE_TYPE(LiquidHomeApplication, liquid_home_application, ADW_TYPE_APPLICATION)

static void liquid_home_application_activate(GApplication *app) {
    GtkWindow *window = liquid_home_window_new(LIQUID_HOME_APPLICATION(app));
    gtk_window_present(window);
}

static void liquid_home_application_class_init(LiquidHomeApplicationClass *klass) {
    G_APPLICATION_CLASS(klass)->activate = liquid_home_application_activate;
}

static void liquid_home_application_init(LiquidHomeApplication *self) {
    g_application_set_application_id(G_APPLICATION(self), LIQUID_HOME_APP_ID);
}

LiquidHomeApplication *liquid_home_application_new(void) {
    return g_object_new(LIQUID_HOME_APPLICATION_TYPE, NULL);
}