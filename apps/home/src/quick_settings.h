#pragma once

#include <gtk/gtk.h>

G_DECLARE_FINAL_TYPE(LiquidQuickSettings, liquid_quick_settings, LIQUID, QUICK_SETTINGS, GtkWidget)

GtkWidget *liquid_quick_settings_new(void);