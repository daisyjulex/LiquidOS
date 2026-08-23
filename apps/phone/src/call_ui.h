#pragma once

#include <gtk/gtk.h>
#include "window.h"

G_DECLARE_FINAL_TYPE(LiquidCallUi, liquid_call_ui, LIQUID, CALL_UI, GtkWidget)

GtkWidget *liquid_call_ui_new(LiquidPhoneWindow *window);
void liquid_call_ui_set_number(LiquidCallUi *self, const char *number);
void liquid_call_ui_set_state(LiquidCallUi *self, const char *state);
void liquid_call_ui_set_duration(LiquidCallUi *self, int seconds);