#include "modem_manager.h"
#include <ModemManager.h>

struct _LiquidModemManager {
    GObject parent;
    MMManager *mm_manager;
    MMModem *modem;
    MMMessaging *messaging;
    MMVoice *voice;
    LiquidPhoneDatabase *db;
    guint signal_id;
};

G_DEFINE_TYPE(LiquidModemManager, liquid_modem_manager, G_TYPE_OBJECT)

static void on_modem_added(MMManager *manager, MMModem *modem, LiquidModemManager *self) {
    if (self->modem) return;
    
    self->modem = g_object_ref(modem);
    g_signal_connect(modem, "notify::state", G_CALLBACK(on_modem_state_changed), self);
    
    self->voice = mm_modem_get_voice(modem);
    self->messaging = mm_modem_get_messaging(modem);
    
    mm_modem_enable(modem, TRUE, NULL, (GAsyncReadyCallback)on_modem_enabled, self);
}

static void on_modem_enabled(GObject *source, GAsyncResult *res, gpointer user_data) {
    LiquidModemManager *self = user_data;
    GError *error = NULL;
    mm_modem_enable_finish(MM_MODEM(source), res, &error);
    if (error) {
        g_warning("Failed to enable modem: %s", error->message);
        g_error_free(error);
    }
}

static void on_modem_state_changed(MMModem *modem, GParamSpec *pspec, LiquidModemManager *self) {
    MMModemState state = mm_modem_get_state(modem);
    if (state == MM_MODEM_STATE_REGISTERED || state == MM_MODEM_STATE_CONNECTED) {
        g_signal_emit(self, signals[MODEM_READY], 0);
    }
}

static void on_call_added(MMVoice *voice, MMCall *call, LiquidModemManager *self) {
    MMCallDirection direction = mm_call_get_direction(call);
    const char *number = mm_call_get_number(call);
    
    if (direction == MM_CALL_DIRECTION_INCOMING) {
        g_signal_emit(self, signals[INCOMING_CALL], 0, number);
    }
}

static void on_sms_received(MMMessaging *messaging, MMModem *modem, const char *path, LiquidModemManager *self) {
    g_signal_emit(self, signals[SMS_RECEIVED], 0, path);
}

static void liquid_modem_manager_init(LiquidModemManager *self) {
    self->mm_manager = mm_manager_new(NULL, NULL, NULL);
    g_signal_connect(self->mm_manager, "modem-added", G_CALLBACK(on_modem_added), self);
    g_signal_connect(self->mm_manager, "modem-removed", G_CALLBACK(on_modem_removed), self);
    
    // Get existing modems
    GList *modems = mm_manager_get_modems(self->mm_manager);
    for (GList *l = modems; l; l = l->next) {
        on_modem_added(self->mm_manager, MM_MODEM(l->data), self);
    }
    g_list_free_full(modems, g_object_unref);
}

static void on_modem_removed(MMManager *manager, MMModem *modem, LiquidModemManager *self) {
    if (self->modem == modem) {
        g_clear_object(&self->modem);
        g_clear_object(&self->voice);
        g_clear_object(&self->messaging);
    }
}

static void liquid_modem_manager_finalize(GObject *object) {
    LiquidModemManager *self = LIQUID_MODEM_MANAGER(object);
    g_clear_object(&self->mm_manager);
    g_clear_object(&self->modem);
    g_clear_object(&self->voice);
    g_clear_object(&self->messaging);
    G_OBJECT_CLASS(liquid_modem_manager_parent_class)->finalize(object);
}

static void liquid_modem_manager_class_init(LiquidModemManagerClass *klass) {
    G_OBJECT_CLASS(klass)->finalize = liquid_modem_manager_finalize;
    
    signals[MODEM_READY] = g_signal_new(
        "modem-ready", G_OBJECT_CLASS_TYPE(klass), G_SIGNAL_RUN_LAST, 0, NULL, NULL,
        g_cclosure_marshal_generic, G_TYPE_NONE, 0);
    signals[INCOMING_CALL] = g_signal_new(
        "incoming-call", G_OBJECT_CLASS_TYPE(klass), G_SIGNAL_RUN_LAST, 0, NULL, NULL,
        g_cclosure_marshal_generic, G_TYPE_NONE, 1, G_TYPE_STRING);
    signals[SMS_RECEIVED] = g_signal_new(
        "sms-received", G_OBJECT_CLASS_TYPE(klass), G_SIGNAL_RUN_LAST, 0, NULL, NULL,
        g_cclosure_marshal_generic, G_TYPE_NONE, 1, G_TYPE_STRING);
}

LiquidModemManager *liquid_modem_manager_new(LiquidPhoneDatabase *db) {
    LiquidModemManager *self = g_object_new(LIQUID_MODEM_MANAGER_TYPE, NULL);
    self->db = db;
    return self;
}

bool liquid_modem_manager_dial(LiquidModemManager *self, const char *number) {
    if (!self->voice) return false;
    
    GError *error = NULL;
    MMCall *call = mm_voice_create_call(self->voice, number, MM_CALL_DIRECTION_OUTGOING, NULL, NULL, &error);
    if (error) {
        g_warning("Dial failed: %s", error->message);
        g_error_free(error);
        return false;
    }
    g_object_unref(call);
    return true;
}

bool liquid_modem_manager_hangup(LiquidModemManager *self) {
    if (!self->voice) return false;
    
    GList *calls = mm_voice_list_calls(self->voice);
    for (GList *l = calls; l; l = l->next) {
        MMCall *call = MM_CALL(l->data);
        if (mm_call_get_state(call) != MM_CALL_STATE_TERMINATED) {
            mm_call_hangup(call, NULL, NULL, NULL);
        }
    }
    g_list_free_full(calls, g_object_unref);
    return true;
}

bool liquid_modem_manager_answer(LiquidModemManager *self) {
    if (!self->voice) return false;
    
    GList *calls = mm_voice_list_calls(self->voice);
    for (GList *l = calls; l; l = l->next) {
        MMCall *call = MM_CALL(l->data);
        if (mm_call_get_state(call) == MM_CALL_STATE_INCOMING ||
            mm_call_get_state(call) == MM_CALL_STATE_RINGING) {
            mm_call_answer(call, NULL, NULL, NULL);
            g_list_free_full(calls, g_object_unref);
            return true;
        }
    }
    g_list_free_full(calls, g_object_unref);
    return false;
}

bool liquid_modem_manager_send_sms(LiquidModemManager *self, const char *number, const char *text) {
    if (!self->messaging) return false;
    
    GError *error = NULL;
    gchar *path = NULL;
    mm_messaging_create_sms(self->messaging, number, text, NULL, &path, &error);
    if (error) {
        g_warning("SMS send failed: %s", error->message);
        g_error_free(error);
        return false;
    }
    
    if (path) {
        MMSms *sms = mm_sms_new(modem, path); // Need modem reference
        mm_sms_send(sms, NULL, NULL, NULL);
        g_object_unref(sms);
        g_free(path);
    }
    return true;
}