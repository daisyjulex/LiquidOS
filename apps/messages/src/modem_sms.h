#pragma once

#include <glib.h>

#define LIQUID_TYPE_MODEM_SMS (liquid_modem_sms_get_type())
G_DECLARE_FINAL_TYPE(LiquidModemSMS, liquid_modem_sms, LIQUID, MODEM_SMS, GObject)

struct _LiquidMessagesDatabase;

LiquidModemSMS *liquid_modem_sms_new(struct _LiquidMessagesDatabase *db);
bool liquid_modem_sms_send(LiquidModemSMS *self, const char *number, const char *text);

#define LIQUID_MODEM_SMS_SIGNAL_SMS_RECEIVED "sms-received"