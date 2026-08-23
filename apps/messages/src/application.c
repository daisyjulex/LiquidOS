#include "application.h"
#include "window.h"

struct _LiquidMessagesApplication {
    AdwApplication parent;
};

G_DEFINE_TYPE(LiquidMessagesApplication, liquid_messages_application, ADW_TYPE_APPLICATION)

static void liquid_messages_application_activate(GApplication *app) {
    GtkWindow *window = liquid_messages_window_new(LIQUID_MESSAGES_APPLICATION(app));
    gtk_window_present(window);
}

static void liquid_messages_application_class_init(LiquidMessagesApplicationClass *klass) {
    G_APPLICATION_CLASS(klass)->activate = liquid_messages_application_activate;
}

static void liquid_messages_application_init(LiquidMessagesApplication *self) {
    g_application_set_application_id(G_APPLICATION(self), LIQUID_MESSAGES_APP_ID);
}

LiquidMessagesApplication *liquid_messages_application_new(void) {
    return g_object_new(LIQUID_MESSAGES_APPLICATION_TYPE, NULL);
}