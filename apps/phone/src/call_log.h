#pragma once

#include <gtk/gtk.h>
#include "window.h"

G_DECLARE_FINAL_TYPE(LiquidCallLog, liquid_call_log, LIQUID, CALL_LOG, GtkWidget)

GtkWidget *liquid_call_log_new(LiquidPhoneWindow *window);