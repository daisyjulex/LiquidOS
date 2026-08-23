#pragma once

#include <gtk/gtk.h>
#include "application.h"

G_DECLARE_FINAL_TYPE(LiquidContactsWindow, liquid_contacts_window, LIQUID, CONTACTS_WINDOW, GtkApplicationWindow)

GtkWindow *liquid_contacts_window_new(LiquidContactsApplication *app);