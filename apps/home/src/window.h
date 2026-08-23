#pragma once

#include <gtk/gtk.h>
#include "application.h"

G_DECLARE_FINAL_TYPE(LiquidHomeWindow, liquid_home_window, LIQUID, HOME_WINDOW, GtkApplicationWindow)

GtkWindow *liquid_home_window_new(LiquidHomeApplication *app);