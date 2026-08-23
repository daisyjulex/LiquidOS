#include "database.h"
#include <sqlite3.h>
#include <glib.h>

struct _LiquidContactsDatabase {
    sqlite3 *db;
    char *path;
};

G_DEFINE_TYPE(LiquidContactsDatabase, liquid_contacts_database, G_TYPE_OBJECT)

static void liquid_contacts_database_finalize(GObject *object) {
    LiquidContactsDatabase *self = LIQUID_CONTACTS_DATABASE(object);
    if (self->db) sqlite3_close(self->db);
    g_free(self->path);
    G_OBJECT_CLASS(liquid_contacts_database_parent_class)->finalize(object);
}

static void liquid_contacts_database_class_init(LiquidContactsDatabaseClass *klass) {
    G_OBJECT_CLASS(klass)->finalize = liquid_contacts_database_finalize;
}

static void liquid_contacts_database_init(LiquidContactsDatabase *self) {
}

LiquidContactsDatabase *liquid_contacts_database_new(const char *path) {
    LiquidContactsDatabase *self = g_object_new(LIQUID_CONTACTS_DATABASE_TYPE, NULL);
    self->path = g_strdup(path);
    
    int rc = sqlite3_open_v2(path, &self->db, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX, NULL);
    if (rc != SQLITE_OK) {
        g_warning("Failed to open contacts database: %s", sqlite3_errmsg(self->db));
        return self;
    }
    
    liquid_contacts_database_migrate(self);
    return self;
}

void liquid_contacts_database_migrate(LiquidContactsDatabase *self) {
    const char *schema = 
        "CREATE TABLE IF NOT EXISTS contacts ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  name TEXT NOT NULL,"
        "  phone TEXT,"
        "  email TEXT,"
        "  avatar TEXT,"
        "  favorite INTEGER DEFAULT 0,"
        "  created INTEGER NOT NULL,"
        "  updated INTEGER NOT NULL"
        ");"
        "CREATE INDEX IF NOT EXISTS idx_contacts_name ON contacts(name);"
        "CREATE INDEX IF NOT EXISTS idx_contacts_phone ON contacts(phone);"
        "CREATE INDEX IF NOT EXISTS idx_contacts_favorite ON contacts(favorite);";
    
    char *err = NULL;
    sqlite3_exec(self->db, schema, NULL, NULL, &err);
    if (err) {
        g_warning("Migration failed: %s", err);
        sqlite3_free(err);
    }
}

int64_t liquid_contacts_database_add(LiquidContactsDatabase *self, Contact *contact) {
    const char *sql = "INSERT INTO contacts (name, phone, email, avatar, favorite, created, updated) "
                      "VALUES (?, ?, ?, ?, ?, strftime('%s', 'now'), strftime('%s', 'now'))";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(self->db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1;
    
    sqlite3_bind_text(stmt, 1, contact->name, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, contact->phone ? contact->phone : "", -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, contact->email ? contact->email : "", -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, contact->avatar ? contact->avatar : "", -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 5, contact->favorite);
    
    int64_t id = -1;
    if (sqlite3_step(stmt) == SQLITE_DONE) {
        id = sqlite3_last_insert_rowid(self->db);
    }
    sqlite3_finalize(stmt);
    return id;
}

bool liquid_contacts_database_update(LiquidContactsDatabase *self, Contact *contact) {
    const char *sql = "UPDATE contacts SET name=?, phone=?, email=?, avatar=?, favorite=?, updated=strftime('%s', 'now') WHERE id=?";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(self->db, sql, -1, &stmt, NULL) != SQLITE_OK) return false;
    
    sqlite3_bind_text(stmt, 1, contact->name, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, contact->phone ? contact->phone : "", -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, contact->email ? contact->email : "", -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, contact->avatar ? contact->avatar : "", -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 5, contact->favorite);
    sqlite3_bind_int64(stmt, 6, contact->id);
    
    bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}

bool liquid_contacts_database_delete(LiquidContactsDatabase *self, int64_t id) {
    const char *sql = "DELETE FROM contacts WHERE id=?";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(self->db, sql, -1, &stmt, NULL) != SQLITE_OK) return false;
    sqlite3_bind_int64(stmt, 1, id);
    
    bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}

GList *liquid_contacts_database_get_all(LiquidContactsDatabase *self, bool favorites_only, const char *query) {
    GString *sql = g_string_new("SELECT id, name, phone, email, avatar, favorite FROM contacts");
    
    if (favorites_only) {
        g_string_append(sql, " WHERE favorite=1");
    }
    
    if (query && *query) {
        if (favorites_only) g_string_append(sql, " AND");
        else g_string_append(sql, " WHERE");
        g_string_append(sql, " (name LIKE ? OR phone LIKE ?)");
    }
    
    g_string_append(sql, " ORDER BY favorite DESC, name ASC");
    
    sqlite3_stmt *stmt;
    GList *list = NULL;
    
    if (sqlite3_prepare_v2(self->db, sql->str, -1, &stmt, NULL) != SQLITE_OK) {
        g_string_free(sql, TRUE);
        return NULL;
    }
    
    if (query && *query) {
        char *like = g_strdup_printf("%%%s%%", query);
        sqlite3_bind_text(stmt, 1, like, -1, g_free);
        sqlite3_bind_text(stmt, 2, like, -1, g_free);
    }
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Contact *c = g_new0(Contact, 1);
        c->id = sqlite3_column_int64(stmt, 0);
        c->name = g_strdup((const char*)sqlite3_column_text(stmt, 1));
        c->phone = g_strdup((const char*)sqlite3_column_text(stmt, 2));
        c->email = g_strdup((const char*)sqlite3_column_text(stmt, 3));
        c->avatar = g_strdup((const char*)sqlite3_column_text(stmt, 4));
        c->favorite = sqlite3_column_int(stmt, 5);
        list = g_list_prepend(list, c);
    }
    
    sqlite3_finalize(stmt);
    g_string_free(sql, TRUE);
    return g_list_reverse(list);
}

Contact *liquid_contacts_database_get(LiquidContactsDatabase *self, int64_t id) {
    const char *sql = "SELECT id, name, phone, email, avatar, favorite FROM contacts WHERE id=?";
    sqlite3_stmt *stmt;
    Contact *c = NULL;
    
    if (sqlite3_prepare_v2(self->db, sql, -1, &stmt, NULL) != SQLITE_OK) return NULL;
    sqlite3_bind_int64(stmt, 1, id);
    
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        c = g_new0(Contact, 1);
        c->id = sqlite3_column_int64(stmt, 0);
        c->name = g_strdup((const char*)sqlite3_column_text(stmt, 1));
        c->phone = g_strdup((const char*)sqlite3_column_text(stmt, 2));
        c->email = g_strdup((const char*)sqlite3_column_text(stmt, 3));
        c->avatar = g_strdup((const char*)sqlite3_column_text(stmt, 4));
        c->favorite = sqlite3_column_int(stmt, 5);
    }
    sqlite3_finalize(stmt);
    return c;
}

void liquid_contacts_database_contact_free(Contact *c) {
    if (!c) return;
    g_free(c->name);
    g_free(c->phone);
    g_free(c->email);
    g_free(c->avatar);
    g_free(c);
}