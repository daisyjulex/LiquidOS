#pragma once

#include <gtk/gtk.h>

G_DECLARE_FINAL_TYPE(LiquidAppGrid, liquid_app_grid, LIQUID, APP_GRID, GtkWidget)

GtkWidget *liquid_app_grid_new(void);

#define LIQUID_APP_GRID_SIGNAL_APP_ACTIVATED "app-activated"