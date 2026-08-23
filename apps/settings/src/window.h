#pragma once

#include <gtk/gtk.h>
#include "application.h"

G_DECLARE_FINAL_TYPE(LiquidSettingsWindow, liquid_settings_window, LIQUID, SETTINGS_WINDOW, GtkApplicationWindow)

GtkWindow *liquid_settings_window_new(LiquidSettingsApplication *app);