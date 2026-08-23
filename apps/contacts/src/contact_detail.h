#pragma once

#include <gtk/gtk.h>

G_DECLARE_FINAL_TYPE(LiquidContactDetail, liquid_contact_detail, LIQUID, CONTACT_DETAIL, GtkWidget)

GtkWidget *liquid_contact_detail_new(LiquidContactsWindow *window);
void liquid_contact_detail_load(LiquidContactDetail *self, GObject *contact);
void liquid_contact_detail_new_contact(LiquidContactDetail *self);

#define LIQUID_CONTACT_DETAIL_SIGNAL_GO_BACK "go-back"