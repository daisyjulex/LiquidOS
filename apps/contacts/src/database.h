#pragma once

#include <glib.h>

#define LIQUID_TYPE_CONTACTS_DATABASE (liquid_contacts_database_get_type())
G_DECLARE_FINAL_TYPE(LiquidContactsDatabase, liquid_contacts_database, LIQUID, CONTACTS_DATABASE, GObject)

typedef struct {
    int64_t id;
    char *name;
    char *phone;
    char *email;
    char *avatar;
    int favorite;
} Contact;

LiquidContactsDatabase *liquid_contacts_database_new(const char *path);
void liquid_contacts_database_migrate(LiquidContactsDatabase *self);

int64_t liquid_contacts_database_add(LiquidContactsDatabase *self, Contact *contact);
bool liquid_contacts_database_update(LiquidContactsDatabase *self, Contact *contact);
bool liquid_contacts_database_delete(LiquidContactsDatabase *self, int64_t id);
GList *liquid_contacts_database_get_all(LiquidContactsDatabase *self, bool favorites_only, const char *query);
Contact *liquid_contacts_database_get(LiquidContactsDatabase *self, int64_t id);
void liquid_contacts_database_contact_free(Contact *c);