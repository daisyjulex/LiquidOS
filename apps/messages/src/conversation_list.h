#pragma once

#include <gtk/gtk.h>

G_DECLARE_FINAL_TYPE(LiquidConversationList, liquid_conversation_list, LIQUID, CONVERSATION_LIST, GtkWidget)

GtkWidget *liquid_conversation_list_new(LiquidMessagesWindow *window);
void liquid_conversation_list_filter(LiquidConversationList *self, const char *query);

#define LIQUID_CONVERSATION_LIST_SIGNAL_CONVERSATION_SELECTED "conversation-selected"