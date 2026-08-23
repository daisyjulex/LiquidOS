#include "contact_list.h"
#include "database.h"

struct _LiquidContactList {
    GtkWidget parent;
    LiquidContactsWindow *window;
    GtkWidget *list_view;
    GtkListStore *store;
    GtkFilterListModel *filter_model;
    GtkCustomFilter *custom_filter;
    char *current_query;
};

G_DEFINE_TYPE(LiquidContactList, liquid_contact_list, GTK_TYPE_WIDGET)

static void on_row_activated(GtkListView *list, guint position, LiquidContactList *self) {
    GtkListItem *item = gtk_list_view_get_item(list, position);
    if (item) {
        GObject *obj = gtk_list_item_get_item(item);
        g_signal_emit(self, signals[CONTACT_SELECTED], 0, obj);
    }
}

static gboolean custom_filter_match(GtkCustomFilter *filter, GObject *item, gpointer user_data) {
    LiquidContactList *self = user_data;
    if (!self->current_query || !*self->current_query) return TRUE;
    
    const char *name = g_object_get_data(item, "name");
    const char *phone = g_object_get_data(item, "phone");
    
    if (name && strcasestr(name, self->current_query)) return TRUE;
    if (phone && strcasestr(phone, self->current_query)) return TRUE;
    return FALSE;
}

static void liquid_contact_list_init(LiquidContactList *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    
    self->store = gtk_list_store_new(5, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_BOOLEAN);
    
    // Sample data
    struct { const char *name; const char *phone; const char *email; const char *avatar; bool favorite; } contacts[] = {
        {"Maria Silva", "+55 11 99999-9999", "maria@email.com", NULL, true},
        {"João Santos", "+55 11 88888-8888", "joao@email.com", NULL, false},
        {"Ana Costa", "+55 11 77777-7777", "ana@email.com", NULL, true},
        {"Pedro Oliveira", "+55 11 66666-6666", NULL, NULL, false},
        {"Lucia Ferreira", "+55 11 55555-5555", "lucia@email.com", NULL, false},
    };
    
    for (size_t i = 0; i < G_N_ELEMENTS(contacts); i++) {
        GObject *obj = g_object_new(G_TYPE_OBJECT, NULL);
        g_object_set_data_full(obj, "name", g_strdup(contacts[i].name), g_free);
        g_object_set_data_full(obj, "phone", g_strdup(contacts[i].phone), g_free);
        g_object_set_data_full(obj, "email", contacts[i].email ? g_strdup(contacts[i].email) : NULL, g_free);
        g_object_set_data(obj, "avatar", contacts[i].avatar ? g_strdup(contacts[i].avatar) : NULL);
        g_object_set_data(obj, "favorite", GINT_TO_POINTER(contacts[i].favorite));
        gtk_list_store_append(self->store, NULL);
        gtk_list_store_set(self->store, &iter, 0, obj, -1);
    }
    
    self->custom_filter = gtk_custom_filter_new(custom_filter_match, self, NULL);
    self->filter_model = gtk_filter_list_model_new(G_LIST_MODEL(self->store), GTK_FILTER(self->custom_filter));
    
    GtkWidget *factory = gtk_signal_list_item_factory_new();
    g_signal_connect(factory, "setup", G_CALLBACK(+[](GtkSignalListItemFactory *factory, GtkListItem *item) {
        GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
        gtk_widget_set_margin_top(box, 12);
        gtk_widget_set_margin_bottom(box, 12);
        gtk_widget_set_margin_start(box, 16);
        gtk_widget_set_margin_end(box, 16);
        gtk_widget_add_css_class(box, "liquid-contact-row");
        
        GtkWidget *avatar = gtk_image_new_from_icon_name("avatar-default-symbolic");
        gtk_widget_set_size_request(avatar, 56, 56);
        gtk_widget_add_css_class(avatar, "liquid-avatar");
        
        GtkWidget *text_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
        gtk_widget_set_hexpand(text_box, TRUE);
        
        GtkWidget *name = gtk_label_new("");
        gtk_label_set_xalign(GTK_LABEL(name), 0);
        gtk_widget_add_css_class(name, "liquid-contact-name");
        
        GtkWidget *phone = gtk_label_new("");
        gtk_label_set_xalign(GTK_LABEL(phone), 0);
        gtk_widget_add_css_class(phone, "liquid-contact-phone");
        
        gtk_box_append(GTK_BOX(text_box), name);
        gtk_box_append(GTK_BOX(text_box), phone);
        gtk_box_append(GTK_BOX(box), avatar);
        gtk_box_append(GTK_BOX(box), text_box);
        
        gtk_list_item_set_child(item, box);
    }), NULL);
    
    g_signal_connect(factory, "bind", G_CALLBACK(+[](GtkSignalListItemFactory *factory, GtkListItem *item) {
        GObject *obj = gtk_list_item_get_item(item);
        GtkWidget *box = gtk_list_item_get_child(item);
        GtkWidget *avatar = gtk_widget_get_first_child(box);
        GtkWidget *text_box = gtk_widget_get_next_sibling(avatar);
        GtkWidget *name = gtk_widget_get_first_child(text_box);
        GtkWidget *phone = gtk_widget_get_next_sibling(name);
        
        const char *name_str = g_object_get_data(obj, "name");
        const char *phone_str = g_object_get_data(obj, "phone");
        bool favorite = GPOINTER_TO_INT(g_object_get_data(obj, "favorite"));
        
        gtk_label_set_text(GTK_LABEL(name), name_str);
        gtk_label_set_text(GTK_LABEL(phone), phone_str);
        if (favorite) gtk_widget_add_css_class(name, "favorite");
    }), NULL);
    
    GtkWidget *selection = gtk_single_selection_new(G_LIST_MODEL(self->filter_model));
    self->list_view = gtk_list_view_new(GTK_SELECTION_MODEL(selection), factory);
    gtk_widget_set_vexpand(self->list_view, TRUE);
    gtk_widget_add_css_class(self->list_view, "liquid-contact-list");
    g_signal_connect(self->list_view, "activate", G_CALLBACK(on_row_activated), self);
    
    GtkWidget *scrolled = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), self->list_view);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_widget_set_vexpand(scrolled, TRUE);
    gtk_box_append(GTK_BOX(self), scrolled);
}

static void liquid_contact_list_class_init(LiquidContactListClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-contact-list");
    signals[CONTACT_SELECTED] = g_signal_new(
        "contact-selected",
        G_OBJECT_CLASS_TYPE(klass),
        G_SIGNAL_RUN_LAST,
        0, NULL, NULL,
        g_cclosure_marshal_generic,
        G_TYPE_NONE, 1, G_TYPE_OBJECT
    );
}

GtkWidget *liquid_contact_list_new(LiquidContactsWindow *window) {
    LiquidContactList *self = g_object_new(LIQUID_CONTACT_LIST_TYPE, NULL);
    self->window = window;
    return GTK_WIDGET(self);
}

void liquid_contact_list_filter(LiquidContactList *self, const char *query) {
    g_free(self->current_query);
    self->current_query = g_strdup(query);
    gtk_filter_changed(GTK_FILTER(self->custom_filter), GTK_FILTER_CHANGE_DIFFERENT);
}