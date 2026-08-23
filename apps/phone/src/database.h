#pragma once

#include <glib.h>

#define LIQUID_TYPE_PHONE_DATABASE (liquid_phone_database_get_type())
G_DECLARE_FINAL_TYPE(LiquidPhoneDatabase, liquid_phone_database, LIQUID, PHONE_DATABASE, GObject)

typedef struct {
    char *number;
    char *name;
    int type;      // 1=incoming, 2=outgoing, 3=missed
    int duration;
    int64_t timestamp;
} CallRecord;

LiquidPhoneDatabase *liquid_phone_database_new(const char *path);
void liquid_phone_database_migrate(LiquidPhoneDatabase *self);
bool liquid_phone_database_add_call(LiquidPhoneDatabase *self, const char *number, const char *name, int type, int duration);
GList *liquid_phone_database_get_calls(LiquidPhoneDatabase *self, int limit);
void liquid_phone_database_call_record_free(CallRecord *rec);