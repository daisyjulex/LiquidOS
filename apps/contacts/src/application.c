#include "application.h"
#include "window.h"

struct _LiquidContactsApplication {
    AdwApplication parent;
};

G_DEFINE_TYPE(LiquidContactsApplication, liquid_contacts_application, ADW_TYPE_APPLICATION)

static void liquid_contacts_application_activate(GApplication *app) {
    GtkWindow *window = liquid_contacts_window_new(LIQUID_CONTACTS_APPLICATION(app));
    gtk_window_present(window);
}

static void liquid_contacts_application_class_init(LiquidContactsApplicationClass *klass) {
    G_APPLICATION_CLASS(klass)->activate = liquid_contacts_application_activate;
}

static void liquid_contacts_application_init(LiquidContactsApplication *self) {
    g_application_set_application_id(G_APPLICATION(self), LIQUID_CONTACTS_APP_ID);
}

LiquidContactsApplication *liquid_contacts_application_new(void) {
    return g_object_new(LIQUID_CONTACTS_APPLICATION_TYPE, NULL);
}