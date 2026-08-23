#pragma once

#include <gtk/gtk.h>
#include "window.h"

G_DECLARE_FINAL_TYPE(LiquidDialer, liquid_dialer, LIQUID, DIALER, GtkWidget)

GtkWidget *liquid_dialer_new(LiquidPhoneWindow *window);
const char *liquid_dialer_get_number(LiquidDialer *self);
void liquid_dialer_clear(LiquidDialer *self);