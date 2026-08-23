#include "contact_detail.h"

struct _LiquidContactDetail {
    GtkWidget parent;
    LiquidContactsWindow *window;
    GObject *current_contact;
    GtkWidget *avatar;
    GtkWidget *name_label;
    GtkWidget *phone_label;
    GtkWidget *email_label;
    GtkWidget *call_btn;
    GtkWidget *message_btn;
    GtkWidget *edit_btn;
    GtkWidget *favorite_btn;
    bool is_new;
};

G_DEFINE_TYPE(LiquidContactDetail, liquid_contact_detail, GTK_TYPE_WIDGET)

static void on_back_clicked(GtkButton *btn, LiquidContactDetail *self) {
    g_signal_emit(self, signals[GO_BACK], 0);
}

static void on_call_clicked(GtkButton *btn, LiquidContactDetail *self) {
    const char *phone = g_object_get_data(self->current_contact, "phone");
    if (phone) {
        // TODO: Launch phone app with number
    }
}

static void on_message_clicked(GtkButton *btn, LiquidContactDetail *self) {
    const char *phone = g_object_get_data(self->current_contact, "phone");
    if (phone) {
        // TODO: Launch messages app with number
    }
}

static void on_edit_clicked(GtkButton *btn, LiquidContactDetail *self) {
    // TODO: Open editor
}

static void on_favorite_clicked(GtkButton *btn, LiquidContactDetail *self) {
    bool fav = GPOINTER_TO_INT(g_object_get_data(self->current_contact, "favorite"));
    fav = !fav;
    g_object_set_data(self->current_contact, "favorite", GINT_TO_POINTER(fav));
    gtk_widget_toggle_class_name(GTK_WIDGET(btn), "active");
}

static void liquid_contact_detail_init(LiquidContactDetail *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    gtk_widget_add_css_class(GTK_WIDGET(self), "liquid-contact-detail");
    
    // Header
    GtkWidget *header = adw_header_bar_new();
    gtk_widget_add_css_class(header, "flat");
    
    GtkWidget *back_btn = gtk_button_new_from_icon_name("go-previous-symbolic");
    gtk_widget_add_css_class(back_btn, "liquid-action");
    g_signal_connect(back_btn, "clicked", G_CALLBACK(on_back_clicked), self);
    adw_header_bar_pack_start(ADW_HEADER_BAR(header), back_btn);
    
    self->edit_btn = gtk_button_new_from_icon_name("document-edit-symbolic");
    gtk_widget_add_css_class(self->edit_btn, "liquid-action");
    g_signal_connect(self->edit_btn, "clicked", G_CALLBACK(on_edit_clicked), self);
    adw_header_bar_pack_end(ADW_HEADER_BAR(header), self->edit_btn);
    
    GtkWidget *toolbar = adw_toolbar_view_new();
    adw_toolbar_view_set_top_bars(ADW_TOOLBAR_VIEW(toolbar), header);
    gtk_box_append(GTK_BOX(self), toolbar);
    
    // Content
    GtkWidget *scrolled = gtk_scrolled_window_new();
    gtk_widget_set_vexpand(scrolled, TRUE);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    
    GtkWidget *content = gtk_box_new(GTK_ORIENTATION_VERTICAL, 24);
    gtk_widget_set_margin_top(content, 24);
    gtk_widget_set_margin_bottom(content, 24);
    gtk_widget_set_margin_start(content, 24);
    gtk_widget_set_margin_end(content, 24);
    gtk_widget_set_valign(content, GTK_ALIGN_START);
    
    // Avatar & Name
    GtkWidget *top_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_widget_set_halign(top_box, GTK_ALIGN_CENTER);
    
    self->avatar = gtk_image_new_from_icon_name("avatar-default-symbolic");
    gtk_widget_set_size_request(self->avatar, 120, 120);
    gtk_widget_add_css_class(self->avatar, "liquid-avatar-large");
    
    self->name_label = gtk_label_new("");
    gtk_widget_add_css_class(self->name_label, "liquid-title-large");
    
    gtk_box_append(GTK_BOX(top_box), self->avatar);
    gtk_box_append(GTK_BOX(top_box), self->name_label);
    gtk_box_append(GTK_BOX(content), top_box);
    
    // Actions
    GtkWidget *actions = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
    gtk_widget_set_halign(actions, GTK_ALIGN_CENTER);
    
    self->call_btn = gtk_button_new_with_label("Ligar");
    gtk_widget_add_css_class(self->call_btn, "liquid-action-btn");
    gtk_widget_add_css_class(self->call_btn, "suggested-action");
    g_signal_connect(self->call_btn, "clicked", G_CALLBACK(on_call_clicked), self);
    
    self->message_btn = gtk_button_new_with_label("Mensagem");
    gtk_widget_add_css_class(self->message_btn, "liquid-action-btn");
    g_signal_connect(self->message_btn, "clicked", G_CALLBACK(on_message_clicked), self);
    
    self->favorite_btn = gtk_button_new_from_icon_name("emblem-favorite-symbolic");
    gtk_widget_add_css_class(self->favorite_btn, "liquid-action-btn");
    gtk_widget_add_css_class(self->favorite_btn, "circular");
    g_signal_connect(self->favorite_btn, "clicked", G_CALLBACK(on_favorite_clicked), self);
    
    gtk_box_append(GTK_BOX(actions), self->call_btn);
    gtk_box_append(GTK_BOX(actions), self->message_btn);
    gtk_box_append(GTK_BOX(actions), self->favorite_btn);
    gtk_box_append(GTK_BOX(content), actions);
    
    // Details
    GtkWidget *details = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_widget_add_css_class(details, "liquid-details");
    
    self->phone_label = gtk_label_new("");
    gtk_widget_add_css_class(self->phone_label, "liquid-detail-item");
    
    self->email_label = gtk_label_new("");
    gtk_widget_add_css_class(self->email_label, "liquid-detail-item");
    
    gtk_box_append(GTK_BOX(details), self->phone_label);
    gtk_box_append(GTK_BOX(details), self->email_label);
    gtk_box_append(GTK_BOX(content), details);
    
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), content);
    adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(toolbar), scrolled);
}

static void liquid_contact_detail_class_init(LiquidContactDetailClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-contact-detail");
    signals[GO_BACK] = g_signal_new(
        "go-back",
        G_OBJECT_CLASS_TYPE(klass),
        G_SIGNAL_RUN_LAST,
        0, NULL, NULL,
        g_cclosure_marshal_generic,
        G_TYPE_NONE, 0
    );
}

GtkWidget *liquid_contact_detail_new(LiquidContactsWindow *window) {
    LiquidContactDetail *self = g_object_new(LIQUID_CONTACT_DETAIL_TYPE, NULL);
    self->window = window;
    self->is_new = false;
    return GTK_WIDGET(self);
}

void liquid_contact_detail_load(LiquidContactDetail *self, GObject *contact) {
    self->current_contact = contact;
    self->is_new = false;
    
    const char *name = g_object_get_data(contact, "name");
    const char *phone = g_object_get_data(contact, "phone");
    const char *email = g_object_get_data(contact, "email");
    bool favorite = GPOINTER_TO_INT(g_object_get_data(contact, "favorite"));
    
    gtk_label_set_text(GTK_LABEL(self->name_label), name ? name : "");
    gtk_label_set_text(GTK_LABEL(self->phone_label), phone ? phone : "");
    gtk_label_set_text(GTK_LABEL(self->email_label), email ? email : "");
    gtk_widget_set_visible(self->email_label, email != NULL);
    
    if (favorite) gtk_widget_add_css_class(self->favorite_btn, "active");
    else gtk_widget_remove_css_class(self->favorite_btn, "active");
}

void liquid_contact_detail_new_contact(LiquidContactDetail *self) {
    self->current_contact = g_object_new(G_TYPE_OBJECT, NULL);
    self->is_new = true;
    
    gtk_label_set_text(GTK_LABEL(self->name_label), "Novo Contato");
    gtk_label_set_text(GTK_LABEL(self->phone_label), "");
    gtk_label_set_text(GTK_LABEL(self->email_label), "");
    gtk_widget_set_visible(self->email_label, FALSE);
    gtk_widget_remove_css_class(self->favorite_btn, "active");
}