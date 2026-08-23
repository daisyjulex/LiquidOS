#pragma once

#include <gtk/gtk.h>

G_DECLARE_FINAL_TYPE(LiquidMessageComposer, liquid_message_composer, LIQUID, MESSAGE_COMPOSER, GtkWidget)

GtkWidget *liquid_message_composer_new(LiquidConversationView *view);
const char *liquid_message_composer_get_text(LiquidMessageComposer *self);
void liquid_message_composer_clear(LiquidMessageComposer *self);

#define LIQUID_MESSAGE_COMPOSER_SIGNAL_SEND "send"