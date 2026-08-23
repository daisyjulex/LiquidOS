#pragma once

#include <gtk/gtk.h>

G_DECLARE_FINAL_TYPE(LiquidAboutPage, liquid_about_page, LIQUID, ABOUT_PAGE, GtkWidget)

GtkWidget *liquid_about_page_new(void);