#pragma once

#include <gtk/gtk.h>
#include "application.h"

G_DECLARE_FINAL_TYPE(LiquidMessagesWindow, liquid_messages_window, LIQUID, MESSAGES_WINDOW, GtkApplicationWindow)

GtkWindow *liquid_messages_window_new(LiquidMessagesApplication *app);