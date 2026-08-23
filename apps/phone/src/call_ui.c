#include "call_ui.h"

struct _LiquidCallUi {
    GtkWidget parent;
    LiquidPhoneWindow *window;
    GtkWidget *contact_name;
    GtkWidget *contact_number;
    GtkWidget *call_state;
    GtkWidget *duration_label;
    GtkWidget *avatar;
    GtkWidget *end_btn;
    GtkWidget *mute_btn;
    GtkWidget *speaker_btn;
    GtkWidget *keypad_btn;
    GtkWidget *add_call_btn;
    GtkWidget *contacts_btn;
    int call_duration;
    guint timer_id;
};

G_DEFINE_TYPE(LiquidCallUi, liquid_call_ui, GTK_TYPE_WIDGET)

static void on_end_clicked(GtkButton *btn, LiquidCallUi *self) {
    liquid_phone_window_show_dialer(self->window);
    if (self->timer_id) {
        g_source_remove(self->timer_id);
        self->timer_id = 0;
    }
    self->call_duration = 0;
}

static void on_mute_clicked(GtkButton *btn, LiquidCallUi *self) {
    gtk_widget_toggle_class_name(GTK_WIDGET(btn), "active");
}

static void on_speaker_clicked(GtkButton *btn, LiquidCallUi *self) {
    gtk_widget_toggle_class_name(GTK_WIDGET(btn), "active");
}

static gboolean update_duration(gpointer user_data) {
    LiquidCallUi *self = user_data;
    self->call_duration++;
    int mins = self->call_duration / 60;
    int secs = self->call_duration % 60;
    char buf[16];
    g_snprintf(buf, sizeof(buf), "%02d:%02d", mins, secs);
    gtk_label_set_text(GTK_LABEL(self->duration_label), buf);
    return G_SOURCE_CONTINUE;
}

static void liquid_call_ui_init(LiquidCallUi *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    gtk_widget_add_css_class(GTK_WIDGET(self), "liquid-call-ui");
    
    // Contact info area
    GtkWidget *info_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_valign(info_box, GTK_ALIGN_CENTER);
    gtk_widget_set_halign(info_box, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_top(info_box, 80);
    gtk_widget_set_margin_bottom(info_box, 40);
    gtk_widget_add_css_class(info_box, "liquid-call-info");
    
    self->avatar = gtk_image_new_from_icon_name("avatar-default-symbolic");
    gtk_widget_set_size_request(self->avatar, 120, 120);
    gtk_widget_add_css_class(self->avatar, "liquid-avatar");
    gtk_box_append(GTK_BOX(info_box), self->avatar);
    
    self->contact_name = gtk_label_new("Contato");
    gtk_widget_add_css_class(self->contact_name, "liquid-title");
    gtk_box_append(GTK_BOX(info_box), self->contact_name);
    
    self->contact_number = gtk_label_new("");
    gtk_widget_add_css_class(self->contact_number, "liquid-subtitle");
    gtk_box_append(GTK_BOX(info_box), self->contact_number);
    
    self->call_state = gtk_label_new("Chamando...");
    gtk_widget_add_css_class(self->call_state, "liquid-call-state");
    gtk_box_append(GTK_BOX(info_box), self->call_state);
    
    self->duration_label = gtk_label_new("00:00");
    gtk_widget_add_css_class(self->duration_label, "liquid-duration");
    gtk_widget_set_visible(self->duration_label, FALSE);
    gtk_box_append(GTK_BOX(info_box), self->duration_label);
    
    gtk_box_append(GTK_BOX(self), info_box);
    
    // Control buttons
    GtkWidget *controls = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
    gtk_widget_set_halign(controls, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_bottom(controls, 40);
    gtk_widget_add_css_class(controls, "liquid-call-controls");
    
    self->mute_btn = gtk_button_new_from_icon_name("microphone-sensitivity-muted-symbolic");
    gtk_widget_add_css_class(self->mute_btn, "liquid-call-btn");
    gtk_widget_set_size_request(self->mute_btn, 64, 64);
    g_signal_connect(self->mute_btn, "clicked", G_CALLBACK(on_mute_clicked), self);
    
    self->keypad_btn = gtk_button_new_from_icon_name("keypad-symbolic");
    gtk_widget_add_css_class(self->keypad_btn, "liquid-call-btn");
    gtk_widget_set_size_request(self->keypad_btn, 64, 64);
    
    self->end_btn = gtk_button_new_from_icon_name("call-end-symbolic");
    gtk_widget_add_css_class(self->end_btn, "liquid-call-btn");
    gtk_widget_add_css_class(self->end_btn, "destructive-action");
    gtk_widget_set_size_request(self->end_btn, 72, 72);
    g_signal_connect(self->end_btn, "clicked", G_CALLBACK(on_end_clicked), self);
    
    self->speaker_btn = gtk_button_new_from_icon_name("audio-output-speaker-symbolic");
    gtk_widget_add_css_class(self->speaker_btn, "liquid-call-btn");
    gtk_widget_set_size_request(self->speaker_btn, 64, 64);
    g_signal_connect(self->speaker_btn, "clicked", G_CALLBACK(on_speaker_clicked), self);
    
    self->add_call_btn = gtk_button_new_from_icon_name("call-start-symbolic");
    gtk_widget_add_css_class(self->add_call_btn, "liquid-call-btn");
    gtk_widget_set_size_request(self->add_call_btn, 64, 64);
    
    self->contacts_btn = gtk_button_new_from_icon_name("contacts-symbolic");
    gtk_widget_add_css_class(self->contacts_btn, "liquid-call-btn");
    gtk_widget_set_size_request(self->contacts_btn, 64, 64);
    
    gtk_box_append(GTK_BOX(controls), self->mute_btn);
    gtk_box_append(GTK_BOX(controls), self->keypad_btn);
    gtk_box_append(GTK_BOX(controls), self->end_btn);
    gtk_box_append(GTK_BOX(controls), self->speaker_btn);
    gtk_box_append(GTK_BOX(controls), self->add_call_btn);
    gtk_box_append(GTK_BOX(controls), self->contacts_btn);
    
    gtk_box_append(GTK_BOX(self), controls);
}

static void liquid_call_ui_class_init(LiquidCallUiClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-call-ui");
}

GtkWidget *liquid_call_ui_new(LiquidPhoneWindow *window) {
    LiquidCallUi *self = g_object_new(LIQUID_CALL_UI_TYPE, NULL);
    self->window = window;
    self->call_duration = 0;
    self->timer_id = 0;
    return GTK_WIDGET(self);
}

void liquid_call_ui_set_number(LiquidCallUi *self, const char *number) {
    gtk_label_set_text(GTK_LABEL(self->contact_number), number);
    // TODO: Lookup contact name
    gtk_label_set_text(GTK_LABEL(self->contact_name), "Desconhecido");
}

void liquid_call_ui_set_state(LiquidCallUi *self, const char *state) {
    gtk_label_set_text(GTK_LABEL(self->call_state), state);
    
    if (strcmp(state, "Em chamada") == 0 || strcmp(state, "Connected") == 0) {
        gtk_widget_set_visible(self->duration_label, TRUE);
        if (!self->timer_id) {
            self->timer_id = g_timeout_add_seconds(1, update_duration, self);
        }
    } else {
        gtk_widget_set_visible(self->duration_label, FALSE);
        if (self->timer_id) {
            g_source_remove(self->timer_id);
            self->timer_id = 0;
        }
        self->call_duration = 0;
    }
}

void liquid_call_ui_set_duration(LiquidCallUi *self, int seconds) {
    self->call_duration = seconds;
    int mins = seconds / 60;
    int secs = seconds % 60;
    char buf[16];
    g_snprintf(buf, sizeof(buf), "%02d:%02d", mins, secs);
    gtk_label_set_text(GTK_LABEL(self->duration_label), buf);
}