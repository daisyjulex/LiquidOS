#pragma once

#include <gtk/gtk.h>

G_DECLARE_FINAL_TYPE(LiquidContactList, liquid_contact_list, LIQUID, CONTACT_LIST, GtkWidget)

GtkWidget *liquid_contact_list_new(LiquidContactsWindow *window);
void liquid_contact_list_filter(LiquidContactList *self, const char *query);

#define LIQUID_CONTACT_LIST_SIGNAL_CONTACT_SELECTED "contact-selected"