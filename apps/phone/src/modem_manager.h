#pragma once

#include <glib.h>
#include <ModemManager.h>

#define LIQUID_TYPE_MODEM_MANAGER (liquid_modem_manager_get_type())
G_DECLARE_FINAL_TYPE(LiquidModemManager, liquid_modem_manager, LIQUID, MODEM_MANAGER, GObject)

struct _LiquidPhoneDatabase;

LiquidModemManager *liquid_modem_manager_new(struct _LiquidPhoneDatabase *db);

bool liquid_modem_manager_dial(LiquidModemManager *self, const char *number);
bool liquid_modem_manager_hangup(LiquidModemManager *self);
bool liquid_modem_manager_answer(LiquidModemManager *self);
bool liquid_modem_manager_send_sms(LiquidModemManager *self, const char *number, const char *text);

#define LIQUID_MODEM_MANAGER_SIGNAL_MODEM_READY "modem-ready"
#define LIQUID_MODEM_MANAGER_SIGNAL_INCOMING_CALL "incoming-call"
#define LIQUID_MODEM_MANAGER_SIGNAL_SMS_RECEIVED "sms-received"