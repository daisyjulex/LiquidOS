#pragma once

#include <gtk/gtk.h>

G_DECLARE_FINAL_TYPE(LiquidConversationView, liquid_conversation_view, LIQUID, CONVERSATION_VIEW, GtkWidget)

GtkWidget *liquid_conversation_view_new(LiquidMessagesWindow *window);
void liquid_conversation_view_load(LiquidConversationView *self, GObject *conversation);
void liquid_conversation_view_new_message(LiquidConversationView *self);

#define LIQUID_CONVERSATION_VIEW_SIGNAL_GO_BACK "go-back"