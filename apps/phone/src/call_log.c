#include "call_log.h"

struct _LiquidCallLog {
    GtkWidget parent;
    LiquidPhoneWindow *window;
    GtkWidget *list;
    GtkListStore *store;
};

G_DEFINE_TYPE(LiquidCallLog, liquid_call_log, GTK_TYPE_WIDGET)

static void on_row_activated(GtkListView *list, guint position, LiquidCallLog *self) {
    GtkListItem *item = gtk_list_view_get_item(list, position);
    if (item) {
        GObject *obj = gtk_list_item_get_item(item);
        const char *number = g_object_get_data(obj, "number");
        if (number) {
            liquid_dialer_clear(LIQUID_DIALER(self->window->dialer));
            // TODO: Set number and initiate call
        }
    }
}

static void liquid_call_log_init(LiquidCallLog *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    
    // Header
    GtkWidget *header = adw_header_bar_new();
    adw_header_bar_set_title_widget(ADW_HEADER_BAR(header), gtk_label_new("Recentes"));
    gtk_widget_add_css_class(header, "flat");
    
    // List
    self->store = gtk_list_store_new(4, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);
    
    // Sample data
    gtk_list_store_insert_with_values(self->store, NULL, -1,
        0, "Mãe", 1, "+55 11 99999-9999", 2, "00:05", 3, 1, -1);
    gtk_list_store_insert_with_values(self->store, NULL, -1,
        0, "Trabalho", 1, "+55 11 88888-8888", 2, "02:30", 3, 2, -1);
    gtk_list_store_insert_with_values(self->store, NULL, -1,
        0, "Pizza Place", 1, "+55 11 77777-7777", 2, "00:00", 3, 3, -1);
    
    GtkWidget *factory = gtk_signal_list_item_factory_new();
    g_signal_connect(factory, "setup", G_CALLBACK(+[](GtkSignalListItemFactory *factory, GtkListItem *item) {
        GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
        gtk_widget_set_margin_top(box, 12);
        gtk_widget_set_margin_bottom(box, 12);
        gtk_widget_set_margin_start(box, 16);
        gtk_widget_set_margin_end(box, 16);
        gtk_widget_add_css_class(box, "liquid-list-row");
        
        GtkWidget *avatar = gtk_image_new_from_icon_name("avatar-default-symbolic");
        gtk_widget_set_size_request(avatar, 48, 48);
        gtk_widget_add_css_class(avatar, "liquid-avatar-small");
        
        GtkWidget *text_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
        gtk_widget_set_hexpand(text_box, TRUE);
        
        GtkWidget *name = gtk_label_new("");
        gtk_label_set_xalign(GTK_LABEL(name), 0);
        gtk_widget_add_css_class(name, "liquid-list-name");
        
        GtkWidget *details = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
        GtkWidget *number = gtk_label_new("");
        gtk_label_set_xalign(GTK_LABEL(number), 0);
        gtk_widget_add_css_class(number, "liquid-list-number");
        GtkWidget *time = gtk_label_new("");
        gtk_widget_add_css_class(time, "liquid-list-time");
        
        gtk_box_append(GTK_BOX(details), number);
        gtk_box_append(GTK_BOX(details), time);
        gtk_box_append(GTK_BOX(text_box), name);
        gtk_box_append(GTK_BOX(text_box), details);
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
        GtkWidget *details = gtk_widget_get_next_sibling(name);
        GtkWidget *number = gtk_widget_get_first_child(details);
        GtkWidget *time = gtk_widget_get_next_sibling(number);
        
        const char *name_str = g_object_get_data(obj, "name");
        const char *number_str = g_object_get_data(obj, "number");
        const char *time_str = g_object_get_data(obj, "time");
        int type = GPOINTER_TO_INT(g_object_get_data(obj, "type"));
        
        gtk_label_set_text(GTK_LABEL(name), name_str);
        gtk_label_set_text(GTK_LABEL(number), number_str);
        gtk_label_set_text(GTK_LABEL(time), time_str);
        
        // Call type icon on avatar
        const char *icon = type == 1 ? "call-incoming-symbolic" :
                          type == 2 ? "call-outgoing-symbolic" : "call-missed-symbolic";
        gtk_image_set_from_icon_name(GTK_IMAGE(avatar), icon);
    }), NULL);
    
    GtkWidget *selection = gtk_single_selection_new(G_LIST_MODEL(self->store));
    self->list = gtk_list_view_new(GTK_SELECTION_MODEL(selection), factory);
    gtk_widget_set_vexpand(self->list, TRUE);
    gtk_widget_add_css_class(self->list, "liquid-call-list");
    g_signal_connect(self->list, "activate", G_CALLBACK(on_row_activated), self);
    
    GtkWidget *scrolled = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), self->list);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_widget_set_vexpand(scrolled, TRUE);
    
    GtkWidget *toolbar = adw_toolbar_view_new();
    adw_toolbar_view_set_top_bars(ADW_TOOLBAR_VIEW(toolbar), header);
    adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(toolbar), scrolled);
    gtk_box_append(GTK_BOX(self), toolbar);
}

static void liquid_call_log_class_init(LiquidCallLogClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-call-log");
}

GtkWidget *liquid_call_log_new(LiquidPhoneWindow *window) {
    LiquidCallLog *self = g_object_new(LIQUID_CALL_LOG_TYPE, NULL);
    self->window = window;
    return GTK_WIDGET(self);
}