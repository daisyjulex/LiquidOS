#pragma once

#include <gtk/gtk.h>

G_DECLARE_FINAL_TYPE(LiquidNetworkPage, liquid_network_page, LIQUID, NETWORK_PAGE, GtkWidget)

GtkWidget *liquid_network_page_new(void);