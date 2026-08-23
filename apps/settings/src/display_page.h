#pragma once

#include <gtk/gtk.h>

G_DECLARE_FINAL_TYPE(LiquidDisplayPage, liquid_display_page, LIQUID, DISPLAY_PAGE, GtkWidget)

GtkWidget *liquid_display_page_new(void);