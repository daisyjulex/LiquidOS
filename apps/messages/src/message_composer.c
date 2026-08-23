#include "message_composer.h"

struct _LiquidMessageComposer {
    GtkWidget parent;
    LiquidConversationView *view;
    GtkWidget *entry;
    GtkWidget *send_btn;
    GtkWidget *attach_btn;
};

G_DEFINE_TYPE(LiquidMessageComposer, liquid_message_composer, GTK_TYPE_WIDGET)

static void on_entry_changed(GtkEditable *editable, LiquidMessageComposer *self) {
    const char *text = gtk_editable_get_text(editable);
    gtk_widget_set_sensitive(self->send_btn, text && *text);
}

static void on_send_clicked(GtkButton *btn, LiquidMessageComposer *self) {
    g_signal_emit(self, signals[SEND], 0);
}

static void liquid_message_composer_init(LiquidMessageComposer *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_HORIZONTAL, 8));
    gtk_widget_set_margin_top(GTK_WIDGET(self), 8);
    gtk_widget_set_margin_bottom(GTK_WIDGET(self), 8);
    gtk_widget_set_margin_start(GTK_WIDGET(self), 12);
    gtk_widget_set_margin_end(GTK_WIDGET(self), 12);
    gtk_widget_add_css_class(GTK_WIDGET(self), "liquid-composer");
    
    self->attach_btn = gtk_button_new_from_icon_name("attachment-symbolic");
    gtk_widget_add_css_class(self->attach_btn, "liquid-compose-btn");
    gtk_widget_set_size_request(self->attach_btn, 44, 44);
    
    self->entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(self->entry), "Mensagem");
    gtk_widget_set_hexpand(self->entry, TRUE);
    gtk_widget_add_css_class(self->entry, "liquid-compose-entry");
    g_signal_connect(self->entry, "changed", G_CALLBACK(on_entry_changed), self);
    
    self->send_btn = gtk_button_new_from_icon_name("mail-send-symbolic");
    gtk_widget_add_css_class(self->send_btn, "liquid-compose-btn");
    gtk_widget_add_css_class(self->send_btn, "suggested-action");
    gtk_widget_set_size_request(self->send_btn, 44, 44);
    gtk_widget_set_sensitive(self->send_btn, FALSE);
    g_signal_connect(self->send_btn, "clicked", G_CALLBACK(on_send_clicked), self);
    
    gtk_box_append(GTK_BOX(self), self->attach_btn);
    gtk_box_append(GTK_BOX(self), self->entry);
    gtk_box_append(GTK_BOX(self), self->send_btn);
}

static void liquid_message_composer_class_init(LiquidMessageComposerClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-message-composer");
    signals[SEND] = g_signal_new(
        "send",
        G_OBJECT_CLASS_TYPE(klass),
        G_SIGNAL_RUN_LAST,
        0, NULL, NULL,
        g_cclosure_marshal_generic,
        G_TYPE_NONE, 0
    );
}

GtkWidget *liquid_message_composer_new(LiquidConversationView *view) {
    LiquidMessageComposer *self = g_object_new(LIQUID_MESSAGE_COMPOSER_TYPE, NULL);
    self->view = view;
    return GTK_WIDGET(self);
}

const char *liquid_message_composer_get_text(LiquidMessageComposer *self) {
    return gtk_editable_get_text(GTK_EDITABLE(self->entry));
}

void liquid_message_composer_clear(LiquidMessageComposer *self) {
    gtk_editable_set_text(GTK_EDITABLE(self->entry), "");
}