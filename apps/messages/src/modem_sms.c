#include "modem_sms.h"
#include <ModemManager.h>

struct _LiquidModemSMS {
    GObject parent;
    MMManager *mm_manager;
    MMModem *modem;
    MMMessaging *messaging;
    LiquidMessagesDatabase *db;
};

G_DEFINE_TYPE(LiquidModemSMS, liquid_modem_sms, G_TYPE_OBJECT)

static void on_modem_added(MMManager *manager, MMModem *modem, LiquidModemSMS *self) {
    if (self->modem) return;
    
    self->modem = g_object_ref(modem);
    self->messaging = mm_modem_get_messaging(modem);
    
    if (self->messaging) {
        g_signal_connect(self->messaging, "added", G_CALLBACK(on_sms_added), self);
        g_signal_connect(self->messaging, "deleted", G_CALLBACK(on_sms_deleted), self);
    }
    
    mm_modem_enable(modem, TRUE, NULL, NULL, NULL);
}

static void on_sms_added(MMMessaging *messaging, MMSms *sms, LiquidModemSMS *self) {
    const char *number = mm_sms_get_number(sms);
    const char *text = mm_sms_get_text(sms);
    time_t timestamp = mm_sms_get_timestamp(sms);
    
    Message *msg = g_new0(Message, 1);
    msg->address = g_strdup(number);
    msg->body = g_strdup(text);
    msg->type = 1; // incoming
    msg->status = 0;
    msg->timestamp = timestamp;
    
    liquid_messages_database_add_message(self->db, msg);
    liquid_messages_database_message_free(msg);
    
    g_signal_emit(self, signals[SMS_RECEIVED], 0, number, text);
}

static void on_sms_deleted(MMMessaging *messaging, const char *path, LiquidModemSMS *self) {
    // Handle SMS deletion if needed
}

static void on_modem_removed(MMManager *manager, MMModem *modem, LiquidModemSMS *self) {
    if (self->modem == modem) {
        g_clear_object(&self->modem);
        g_clear_object(&self->messaging);
    }
}

static void liquid_modem_sms_init(LiquidModemSMS *self) {
    self->mm_manager = mm_manager_new(NULL, NULL, NULL);
    g_signal_connect(self->mm_manager, "modem-added", G_CALLBACK(on_modem_added), self);
    g_signal_connect(self->mm_manager, "modem-removed", G_CALLBACK(on_modem_removed), self);
    
    GList *modems = mm_manager_get_modems(self->mm_manager);
    for (GList *l = modems; l; l = l->next) {
        on_modem_added(self->mm_manager, MM_MODEM(l->data), self);
    }
    g_list_free_full(modems, g_object_unref);
}

static void liquid_modem_sms_finalize(GObject *object) {
    LiquidModemSMS *self = LIQUID_MODEM_SMS(object);
    g_clear_object(&self->mm_manager);
    g_clear_object(&self->modem);
    g_clear_object(&self->messaging);
    G_OBJECT_CLASS(liquid_modem_sms_parent_class)->finalize(object);
}

static void liquid_modem_sms_class_init(LiquidModemSMSClass *klass) {
    G_OBJECT_CLASS(klass)->finalize = liquid_modem_sms_finalize;
    signals[SMS_RECEIVED] = g_signal_new(
        "sms-received", G_OBJECT_CLASS_TYPE(klass), G_SIGNAL_RUN_LAST, 0, NULL, NULL,
        g_cclosure_marshal_generic, G_TYPE_NONE, 2, G_TYPE_STRING, G_TYPE_STRING);
}

LiquidModemSMS *liquid_modem_sms_new(LiquidMessagesDatabase *db) {
    LiquidModemSMS *self = g_object_new(LIQUID_MODEM_SMS_TYPE, NULL);
    self->db = db;
    return self;
}

bool liquid_modem_sms_send(LiquidModemSMS *self, const char *number, const char *text) {
    if (!self->messaging) return false;
    
    GError *error = NULL;
    gchar *path = NULL;
    mm_messaging_create_sms(self->messaging, number, text, NULL, &path, &error);
    if (error) {
        g_warning("SMS create failed: %s", error->message);
        g_error_free(error);
        return false;
    }
    
    if (path) {
        MMSms *sms = mm_sms_new(self->modem, path);
        mm_sms_send(sms, NULL, (GAsyncReadyCallback)on_sms_sent, self);
        g_object_unref(sms);
        g_free(path);
    }
    return true;
}

static void on_sms_sent(GObject *source, GAsyncResult *res, gpointer user_data) {
    GError *error = NULL;
    mm_sms_send_finish(MM_SMS(source), res, &error);
    if (error) {
        g_warning("SMS send failed: %s", error->message);
        g_error_free(error);
    }
}