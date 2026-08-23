#include "database.h"
#include <sqlite3.h>
#include <glib.h>

struct _LiquidMessagesDatabase {
    sqlite3 *db;
    char *path;
};

G_DEFINE_TYPE(LiquidMessagesDatabase, liquid_messages_database, G_TYPE_OBJECT)

static void liquid_messages_database_finalize(GObject *object) {
    LiquidMessagesDatabase *self = LIQUID_MESSAGES_DATABASE(object);
    if (self->db) sqlite3_close(self->db);
    g_free(self->path);
    G_OBJECT_CLASS(liquid_messages_database_parent_class)->finalize(object);
}

static void liquid_messages_database_class_init(LiquidMessagesDatabaseClass *klass) {
    G_OBJECT_CLASS(klass)->finalize = liquid_messages_database_finalize;
}

static void liquid_messages_database_init(LiquidMessagesDatabase *self) {
}

LiquidMessagesDatabase *liquid_messages_database_new(const char *path) {
    LiquidMessagesDatabase *self = g_object_new(LIQUID_MESSAGES_DATABASE_TYPE, NULL);
    self->path = g_strdup(path);
    
    int rc = sqlite3_open_v2(path, &self->db, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX, NULL);
    if (rc != SQLITE_OK) {
        g_warning("Failed to open messages database: %s", sqlite3_errmsg(self->db));
        return self;
    }
    
    liquid_messages_database_migrate(self);
    return self;
}

void liquid_messages_database_migrate(LiquidMessagesDatabase *self) {
    const char *schema = 
        "CREATE TABLE IF NOT EXISTS conversations ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  address TEXT NOT NULL,"
        "  name TEXT,"
        "  unread_count INTEGER DEFAULT 0,"
        "  last_message TEXT,"
        "  last_timestamp INTEGER,"
        "  UNIQUE(address)"
        ");"
        "CREATE TABLE IF NOT EXISTS messages ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  conversation_id INTEGER NOT NULL,"
        "  address TEXT NOT NULL,"
        "  body TEXT,"
        "  type INTEGER NOT NULL,"
        "  status INTEGER DEFAULT 0,"
        "  timestamp INTEGER NOT NULL,"
        "  FOREIGN KEY(conversation_id) REFERENCES conversations(id)"
        ");"
        "CREATE INDEX IF NOT EXISTS idx_messages_conversation ON messages(conversation_id, timestamp DESC);"
        "CREATE INDEX IF NOT EXISTS idx_messages_address ON messages(address);"
        "CREATE INDEX IF NOT EXISTS idx_conversations_timestamp ON conversations(last_timestamp DESC);";
    
    char *err = NULL;
    sqlite3_exec(self->db, schema, NULL, NULL, &err);
    if (err) {
        g_warning("Migration failed: %s", err);
        sqlite3_free(err);
    }
}

static int64_t get_or_create_conversation(LiquidMessagesDatabase *self, const char *address) {
    const char *sql = "SELECT id FROM conversations WHERE address=?";
    sqlite3_stmt *stmt;
    int64_t conv_id = -1;
    
    if (sqlite3_prepare_v2(self->db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1;
    sqlite3_bind_text(stmt, 1, address, -1, SQLITE_STATIC);
    
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        conv_id = sqlite3_column_int64(stmt, 0);
    }
    sqlite3_finalize(stmt);
    
    if (conv_id == -1) {
        const char *insert = "INSERT INTO conversations (address, last_timestamp) VALUES (?, strftime('%s', 'now'))";
        if (sqlite3_prepare_v2(self->db, insert, -1, &stmt, NULL) == SQLITE_OK) {
            sqlite3_bind_text(stmt, 1, address, -1, SQLITE_STATIC);
            if (sqlite3_step(stmt) == SQLITE_DONE) {
                conv_id = sqlite3_last_insert_rowid(self->db);
            }
            sqlite3_finalize(stmt);
        }
    }
    return conv_id;
}

int64_t liquid_messages_database_add_message(LiquidMessagesDatabase *self, Message *msg) {
    int64_t conv_id = get_or_create_conversation(self, msg->address);
    if (conv_id == -1) return -1;
    
    const char *sql = "INSERT INTO messages (conversation_id, address, body, type, status, timestamp) "
                      "VALUES (?, ?, ?, ?, ?, ?)";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(self->db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1;
    
    sqlite3_bind_int64(stmt, 1, conv_id);
    sqlite3_bind_text(stmt, 2, msg->address, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, msg->body, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 4, msg->type);
    sqlite3_bind_int(stmt, 5, msg->status);
    sqlite3_bind_int64(stmt, 6, msg->timestamp);
    
    int64_t id = -1;
    if (sqlite3_step(stmt) == SQLITE_DONE) {
        id = sqlite3_last_insert_rowid(self->db);
        
        // Update conversation
        const char *update = "UPDATE conversations SET last_message=?, last_timestamp=?, "
                             "unread_count = unread_count + CASE WHEN ? = 1 THEN 1 ELSE 0 END "
                             "WHERE id=?";
        sqlite3_stmt *ustmt;
        if (sqlite3_prepare_v2(self->db, update, -1, &ustmt, NULL) == SQLITE_OK) {
            sqlite3_bind_text(ustmt, 1, msg->body, -1, SQLITE_STATIC);
            sqlite3_bind_int64(ustmt, 2, msg->timestamp);
            sqlite3_bind_int(ustmt, 3, msg->type); // 1 = incoming
            sqlite3_bind_int64(ustmt, 4, conv_id);
            sqlite3_step(ustmt);
            sqlite3_finalize(ustmt);
        }
    }
    sqlite3_finalize(stmt);
    return id;
}

GList *liquid_messages_database_get_conversations(LiquidMessagesDatabase *self) {
    const char *sql = "SELECT c.id, c.address, c.name, c.unread_count, c.last_message, c.last_timestamp "
                      "FROM conversations c ORDER BY c.last_timestamp DESC";
    sqlite3_stmt *stmt;
    GList *list = NULL;
    
    if (sqlite3_prepare_v2(self->db, sql, -1, &stmt, NULL) != SQLITE_OK) return NULL;
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Conversation *c = g_new0(Conversation, 1);
        c->id = sqlite3_column_int64(stmt, 0);
        c->address = g_strdup((const char*)sqlite3_column_text(stmt, 1));
        c->name = g_strdup((const char*)sqlite3_column_text(stmt, 2));
        c->unread_count = sqlite3_column_int(stmt, 3);
        c->last_message = g_strdup((const char*)sqlite3_column_text(stmt, 4));
        c->last_timestamp = sqlite3_column_int64(stmt, 5);
        list = g_list_prepend(list, c);
    }
    sqlite3_finalize(stmt);
    return g_list_reverse(list);
}

GList *liquid_messages_database_get_messages(LiquidMessagesDatabase *self, int64_t conversation_id, int limit) {
    const char *sql = "SELECT id, address, body, type, status, timestamp FROM messages "
                      "WHERE conversation_id=? ORDER BY timestamp DESC LIMIT ?";
    sqlite3_stmt *stmt;
    GList *list = NULL;
    
    if (sqlite3_prepare_v2(self->db, sql, -1, &stmt, NULL) != SQLITE_OK) return NULL;
    sqlite3_bind_int64(stmt, 1, conversation_id);
    sqlite3_bind_int(stmt, 2, limit);
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Message *m = g_new0(Message, 1);
        m->id = sqlite3_column_int64(stmt, 0);
        m->address = g_strdup((const char*)sqlite3_column_text(stmt, 1));
        m->body = g_strdup((const char*)sqlite3_column_text(stmt, 2));
        m->type = sqlite3_column_int(stmt, 3);
        m->status = sqlite3_column_int(stmt, 4);
        m->timestamp = sqlite3_column_int64(stmt, 5);
        list = g_list_prepend(list, m);
    }
    sqlite3_finalize(stmt);
    return g_list_reverse(list);
}

bool liquid_messages_database_mark_read(LiquidMessagesDatabase *self, int64_t conversation_id) {
    const char *sql = "UPDATE conversations SET unread_count=0 WHERE id=?";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(self->db, sql, -1, &stmt, NULL) != SQLITE_OK) return false;
    sqlite3_bind_int64(stmt, 1, conversation_id);
    
    bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}

void liquid_messages_database_message_free(Message *m) {
    if (!m) return;
    g_free(m->address);
    g_free(m->body);
    g_free(m);
}

void liquid_messages_database_conversation_free(Conversation *c) {
    if (!c) return;
    g_free(c->address);
    g_free(c->name);
    g_free(c->last_message);
    g_free(c);
}