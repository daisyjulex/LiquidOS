#include "database.h"
#include <sqlite3.h>
#include <glib.h>

struct _LiquidPhoneDatabase {
    sqlite3 *db;
    char *path;
};

G_DEFINE_TYPE(LiquidPhoneDatabase, liquid_phone_database, G_TYPE_OBJECT)

static void liquid_phone_database_finalize(GObject *object) {
    LiquidPhoneDatabase *self = LIQUID_PHONE_DATABASE(object);
    if (self->db) sqlite3_close(self->db);
    g_free(self->path);
    G_OBJECT_CLASS(liquid_phone_database_parent_class)->finalize(object);
}

static void liquid_phone_database_class_init(LiquidPhoneDatabaseClass *klass) {
    G_OBJECT_CLASS(klass)->finalize = liquid_phone_database_finalize;
}

static void liquid_phone_database_init(LiquidPhoneDatabase *self) {
}

LiquidPhoneDatabase *liquid_phone_database_new(const char *path) {
    LiquidPhoneDatabase *self = g_object_new(LIQUID_PHONE_DATABASE_TYPE, NULL);
    self->path = g_strdup(path);
    
    int rc = sqlite3_open_v2(path, &self->db, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX, NULL);
    if (rc != SQLITE_OK) {
        g_warning("Failed to open database: %s", sqlite3_errmsg(self->db));
        return self;
    }
    
    liquid_phone_database_migrate(self);
    return self;
}

void liquid_phone_database_migrate(LiquidPhoneDatabase *self) {
    const char *schema = 
        "CREATE TABLE IF NOT EXISTS call_log ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  number TEXT NOT NULL,"
        "  name TEXT,"
        "  type INTEGER NOT NULL,"
        "  duration INTEGER DEFAULT 0,"
        "  timestamp INTEGER NOT NULL"
        ");"
        "CREATE INDEX IF NOT EXISTS idx_call_log_timestamp ON call_log(timestamp DESC);"
        "CREATE INDEX IF NOT EXISTS idx_call_log_number ON call_log(number);";
    
    char *err = NULL;
    sqlite3_exec(self->db, schema, NULL, NULL, &err);
    if (err) {
        g_warning("Migration failed: %s", err);
        sqlite3_free(err);
    }
}

bool liquid_phone_database_add_call(LiquidPhoneDatabase *self, const char *number, const char *name, int type, int duration) {
    const char *sql = "INSERT INTO call_log (number, name, type, duration, timestamp) VALUES (?, ?, ?, ?, strftime('%s', 'now'))";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(self->db, sql, -1, &stmt, NULL) != SQLITE_OK) return false;
    
    sqlite3_bind_text(stmt, 1, number, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, name ? name : "", -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 3, type);
    sqlite3_bind_int(stmt, 4, duration);
    
    bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}

GList *liquid_phone_database_get_calls(LiquidPhoneDatabase *self, int limit) {
    const char *sql = "SELECT number, name, type, duration, timestamp FROM call_log ORDER BY timestamp DESC LIMIT ?";
    sqlite3_stmt *stmt;
    GList *list = NULL;
    
    if (sqlite3_prepare_v2(self->db, sql, -1, &stmt, NULL) != SQLITE_OK) return NULL;
    sqlite3_bind_int(stmt, 1, limit);
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        CallRecord *rec = g_new0(CallRecord, 1);
        rec->number = g_strdup((const char*)sqlite3_column_text(stmt, 0));
        rec->name = g_strdup((const char*)sqlite3_column_text(stmt, 1));
        rec->type = sqlite3_column_int(stmt, 2);
        rec->duration = sqlite3_column_int(stmt, 3);
        rec->timestamp = sqlite3_column_int64(stmt, 4);
        list = g_list_prepend(list, rec);
    }
    sqlite3_finalize(stmt);
    return g_list_reverse(list);
}

void liquid_phone_database_call_record_free(CallRecord *rec) {
    g_free(rec->number);
    g_free(rec->name);
    g_free(rec);
}