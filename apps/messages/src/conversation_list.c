#include "conversation_list.h"

struct _LiquidConversationList {
    GtkWidget parent;
    LiquidMessagesWindow *window;
    GtkWidget *list_view;
    GtkListStore *store;
    GtkFilterListModel *filter_model;
    GtkCustomFilter *custom_filter;
    char *current_query;
};

G_DEFINE_TYPE(LiquidConversationList, liquid_conversation_list, GTK_TYPE_WIDGET)

static void on_row_activated(GtkListView *list, guint position, LiquidConversationList *self) {
    GtkListItem *item = gtk_list_view_get_item(list, position);
    if (item) {
        GObject *obj = gtk_list_item_get_item(item);
        g_signal_emit(self, signals[CONVERSATION_SELECTED], 0, obj);
    }
}

static gboolean custom_filter_match(GtkCustomFilter *filter, GObject *item, gpointer user_data) {
    LiquidConversationList *self = user_data;
    if (!self->current_query || !*self->current_query) return TRUE;
    
    const char *name = g_object_get_data(item, "name");
    const char *preview = g_object_get_data(item, "preview");
    
    if (name && strcasestr(name, self->current_query)) return TRUE;
    if (preview && strcasestr(preview, self->current_query)) return TRUE;
    return FALSE;
}

static void liquid_conversation_list_init(LiquidConversationList *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    
    self->store = gtk_list_store_new(6, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_BOOLEAN, G_TYPE_UINT);
    
    // Sample data
    struct { const char *name; const char *phone; const char *preview; const char *time; bool unread; guint count; } convs[] = {
        {"Maria Silva", "+55 11 99999-9999", "Oi, tudo bem?", "10:30", true, 2},
        {"João Santos", "+55 11 88888-8888", "Nos vemos amanhã", "Ontem", false, 0},
        {"Grupo Trabalho", "+55 11 77777-7777", "Maria: Reunião às 14h", "Seg", true, 5},
        {"Ana Costa", "+55 11 66666-6666", "Thumbs up 👍", "Sáb", false, 0},
    };
    
    for (size_t i = 0; i < G_N_ELEMENTS(convs); i++) {
        GObject *obj = g_object_new(G_TYPE_OBJECT, NULL);
        g_object_set_data_full(obj, "name", g_strdup(convs[i].name), g_free);
        g_object_set_data_full(obj, "phone", g_strdup(convs[i].phone), g_free);
        g_object_set_data_full(obj, "preview", g_strdup(convs[i].preview), g_free);
        g_object_set_data_full(obj, "time", g_strdup(convs[i].time), g_free);
        g_object_set_data(obj, "unread", GINT_TO_POINTER(convs[i].unread));
        g_object_set_data(obj, "count", GUINT_TO_POINTER(convs[i].count));
        gtk_list_store_append(self->store, NULL);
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
        gtk_widget_add_css_class(box, "liquid-conv-row");
        
        GtkWidget *avatar = gtk_image_new_from_icon_name("avatar-default-symbolic");
        gtk_widget_set_size_request(avatar, 56, 56);
        gtk_widget_add_css_class(avatar, "liquid-avatar");
        
        GtkWidget *text_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
        gtk_widget_set_hexpand(text_box, TRUE);
        
        GtkWidget *top_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
        GtkWidget *name = gtk_label_new("");
        gtk_label_set_xalign(GTK_LABEL(name), 0);
        gtk_widget_set_hexpand(name, TRUE);
        gtk_widget_add_css_class(name, "liquid-conv-name");
        GtkWidget *time = gtk_label_new("");
        gtk_widget_add_css_class(time, "liquid-conv-time");
        gtk_box_append(GTK_BOX(top_row), name);
        gtk_box_append(GTK_BOX(top_row), time);
        
        GtkWidget *bottom_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
        GtkWidget *preview = gtk_label_new("");
        gtk_label_set_xalign(GTK_LABEL(preview), 0);
        gtk_widget_set_hexpand(preview, TRUE);
        gtk_widget_add_css_class(preview, "liquid-conv-preview");
        GtkWidget *badge = gtk_label_new("");
        gtk_widget_add_css_class(badge, "liquid-badge");
        gtk_widget_set_visible(badge, FALSE);
        gtk_box_append(GTK_BOX(bottom_row), preview);
        gtk_box_append(GTK_BOX(bottom_row), badge);
        
        gtk_box_append(GTK_BOX(text_box), top_row);
        gtk_box_append(GTK_BOX(text_box), bottom_row);
        gtk_box_append(GTK_BOX(box), avatar);
        gtk_box_append(GTK_BOX(box), text_box);
        
        gtk_list_item_set_child(item, box);
    }), NULL);
    
    g_signal_connect(factory, "bind", G_CALLBACK(+[](GtkSignalListItemFactory *factory, GtkListItem *item) {
        GObject *obj = gtk_list_item_get_item(item);
        GtkWidget *box = gtk_list_item_get_child(item);
        GtkWidget *avatar = gtk_widget_get_first_child(box);
        GtkWidget *text_box = gtk_widget_get_next_sibling(avatar);
        GtkWidget *top_row = gtk_widget_get_first_child(text_box);
        GtkWidget *name = gtk_widget_get_first_child(top_row);
        GtkWidget *time = gtk_widget_get_next_sibling(name);
        GtkWidget *bottom_row = gtk_widget_get_next_sibling(top_row);
        GtkWidget *preview = gtk_widget_get_first_child(bottom_row);
        GtkWidget *badge = gtk_widget_get_next_sibling(preview);
        
        const char *name_str = g_object_get_data(obj, "name");
        const char *preview_str = g_object_get_data(obj, "preview");
        const char *time_str = g_object_get_data(obj, "time");
        bool unread = GPOINTER_TO_INT(g_object_get_data(obj, "unread"));
        guint count = GPOINTER_TO_UINT(g_object_get_data(obj, "count"));
        
        gtk_label_set_text(GTK_LABEL(name), name_str);
        gtk_label_set_text(GTK_LABEL(preview), preview_str);
        gtk_label_set_text(GTK_LABEL(time), time_str);
        
        if (unread) {
            gtk_widget_add_css_class(name, "unread");
            if (count > 0) {
                char buf[8];
                g_snprintf(buf, sizeof(buf), "%u", count);
                gtk_label_set_text(GTK_LABEL(badge), buf);
                gtk_widget_set_visible(badge, TRUE);
            }
        } else {
            gtk_widget_remove_css_class(name, "unread");
            gtk_widget_set_visible(badge, FALSE);
        }
    }), NULL);
    
    GtkWidget *selection = gtk_single_selection_new(G_LIST_MODEL(self->filter_model));
    self->list_view = gtk_list_view_new(GTK_SELECTION_MODEL(selection), factory);
    gtk_widget_set_vexpand(self->list_view, TRUE);
    gtk_widget_add_css_class(self->list_view, "liquid-conv-list");
    g_signal_connect(self->list_view, "activate", G_CALLBACK(on_row_activated), self);
    
    GtkWidget *scrolled = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), self->list_view);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_widget_set_vexpand(scrolled, TRUE);
    gtk_box_append(GTK_BOX(self), scrolled);
}

static void liquid_conversation_list_class_init(LiquidConversationListClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-conversation-list");
    signals[CONVERSATION_SELECTED] = g_signal_new(
        "conversation-selected",
        G_OBJECT_CLASS_TYPE(klass),
        G_SIGNAL_RUN_LAST,
        0, NULL, NULL,
        g_cclosure_marshal_generic,
        G_TYPE_NONE, 1, G_TYPE_OBJECT
    );
}

GtkWidget *liquid_conversation_list_new(LiquidMessagesWindow *window) {
    LiquidConversationList *self = g_object_new(LIQUID_CONVERSATION_LIST_TYPE, NULL);
    self->window = window;
    return GTK_WIDGET(self);
}

void liquid_conversation_list_filter(LiquidConversationList *self, const char *query) {
    g_free(self->current_query);
    self->current_query = g_strdup(query);
    gtk_filter_changed(GTK_FILTER(self->custom_filter), GTK_FILTER_CHANGE_DIFFERENT);
}