#pragma once

#include <glib.h>

#define LIQUID_TYPE_MESSAGES_DATABASE (liquid_messages_database_get_type())
G_DECLARE_FINAL_TYPE(LiquidMessagesDatabase, liquid_messages_database, LIQUID, MESSAGES_DATABASE, GObject)

typedef struct {
    int64_t id;
    char *address;
    char *body;
    int type;       // 1=incoming, 2=outgoing
    int status;     // 0=sent, 1=delivered, 2=read, 3=failed
    int64_t timestamp;
} Message;

typedef struct {
    int64_t id;
    char *address;
    char *name;
    int unread_count;
    char *last_message;
    int64_t last_timestamp;
} Conversation;

LiquidMessagesDatabase *liquid_messages_database_new(const char *path);
void liquid_messages_database_migrate(LiquidMessagesDatabase *self);

int64_t liquid_messages_database_add_message(LiquidMessagesDatabase *self, Message *msg);
GList *liquid_messages_database_get_conversations(LiquidMessagesDatabase *self);
GList *liquid_messages_database_get_messages(LiquidMessagesDatabase *self, int64_t conversation_id, int limit);
bool liquid_messages_database_mark_read(LiquidMessagesDatabase *self, int64_t conversation_id);
void liquid_messages_database_message_free(Message *m);
void liquid_messages_database_conversation_free(Conversation *c);