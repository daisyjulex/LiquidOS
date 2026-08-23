#include "application.h"
#include "window.h"

struct _LiquidSettingsApplication {
    AdwApplication parent;
};

G_DEFINE_TYPE(LiquidSettingsApplication, liquid_settings_application, ADW_TYPE_APPLICATION)

static void liquid_settings_application_activate(GApplication *app) {
    GtkWindow *window = liquid_settings_window_new(LIQUID_SETTINGS_APPLICATION(app));
    gtk_window_present(window);
}

static void liquid_settings_application_class_init(LiquidSettingsApplicationClass *klass) {
    G_APPLICATION_CLASS(klass)->activate = liquid_settings_application_activate;
}

static void liquid_settings_application_init(LiquidSettingsApplication *self) {
    g_application_set_application_id(G_APPLICATION(self), LIQUID_SETTINGS_APP_ID);
}

LiquidSettingsApplication *liquid_settings_application_new(void) {
    return g_object_new(LIQUID_SETTINGS_APPLICATION_TYPE, NULL);
}