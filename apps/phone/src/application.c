#include "application.h"
#include "window.h"

struct _LiquidPhoneApplication {
    AdwApplication parent;
};

G_DEFINE_TYPE(LiquidPhoneApplication, liquid_phone_application, ADW_TYPE_APPLICATION)

static void liquid_phone_application_activate(GApplication *app) {
    GtkWindow *window = liquid_phone_window_new(LIQUID_PHONE_APPLICATION(app));
    gtk_window_present(window);
}

static void liquid_phone_application_class_init(LiquidPhoneApplicationClass *klass) {
    G_APPLICATION_CLASS(klass)->activate = liquid_phone_application_activate;
}

static void liquid_phone_application_init(LiquidPhoneApplication *self) {
    g_application_set_application_id(G_APPLICATION(self), LIQUID_PHONE_APP_ID);
    g_application_set_flags(G_APPLICATION(self), G_APPLICATION_DEFAULT_FLAGS | G_APPLICATION_HANDLES_OPEN);
}

LiquidPhoneApplication *liquid_phone_application_new(void) {
    return g_object_new(LIQUID_PHONE_APPLICATION_TYPE, NULL);
}