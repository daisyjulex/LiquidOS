#pragma once

#include <gtk/gtk.h>
#include "application.h"

G_DECLARE_FINAL_TYPE(LiquidPhoneWindow, liquid_phone_window, LIQUID, PHONE_WINDOW, GtkApplicationWindow)

GtkWindow *liquid_phone_window_new(LiquidPhoneApplication *app);