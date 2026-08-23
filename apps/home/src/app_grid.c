#include "app_grid.h"

struct _LiquidAppGrid {
    GtkWidget parent;
    GtkWidget *grid_view;
    GtkListStore *store;
};

G_DEFINE_TYPE(LiquidAppGrid, liquid_app_grid, GTK_TYPE_WIDGET)

static void on_item_activated(GtkGridView *grid, guint position, LiquidAppGrid *self) {
    GtkListItem *item = gtk_grid_view_get_item(grid, position);
    if (item) {
        GObject *obj = gtk_list_item_get_item(item);
        const char *app_id = g_object_get_data(obj, "app-id");
        if (app_id) {
            g_signal_emit(self, signals[APP_ACTIVATED], 0, app_id);
        }
    }
}

static void liquid_app_grid_init(LiquidAppGrid *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    gtk_widget_set_vexpand(GTK_WIDGET(self), TRUE);
    gtk_widget_add_css_class(GTK_WIDGET(self), "liquid-app-grid");

    self->store = gtk_list_store_new(3, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);

    // Core apps
    struct { const char *name; const char *icon; const char *app_id; } apps[] = {
        {"Telefone", "call-start-symbolic", "org.liquid.Phone"},
        {"Contatos", "contacts-symbolic", "org.liquid.Contacts"},
        {"Mensagens", "mail-send-receive-symbolic", "org.liquid.Messages"},
        {"Configurações", "preferences-system-symbolic", "org.liquid.Settings"},
    };

    for (size_t i = 0; i < G_N_ELEMENTS(apps); i++) {
        GObject *obj = g_object_new(G_TYPE_OBJECT, NULL);
        g_object_set_data_full(obj, "name", g_strdup(apps[i].name), g_free);
        g_object_set_data_full(obj, "icon", g_strdup(apps[i].icon), g_free);
        g_object_set_data_full(obj, "app-id", g_strdup(apps[i].app_id), g_free);
        gtk_list_store_append(self->store, NULL);
    }

    GtkWidget *factory = gtk_signal_list_item_factory_new();
    g_signal_connect(factory, "setup", G_CALLBACK(+[](GtkSignalListItemFactory *factory, GtkListItem *item) {
        GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
        gtk_widget_set_margin_top(box, 16);
        gtk_widget_set_margin_bottom(box, 16);
        gtk_widget_set_margin_start(box, 16);
        gtk_widget_set_margin_end(box, 16);
        gtk_widget_add_css_class(box, "liquid-app-item");
        gtk_widget_set_halign(box, GTK_ALIGN_CENTER);
        gtk_widget_set_valign(box, GTK_ALIGN_CENTER);
        
        GtkWidget *icon_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
        gtk_widget_set_halign(icon_box, GTK_ALIGN_CENTER);
        GtkWidget *icon = gtk_image_new_from_icon_name("");
        gtk_widget_set_size_request(icon, 64, 64);
        gtk_widget_add_css_class(icon, "liquid-app-icon");
        gtk_box_append(GTK_BOX(icon_box), icon);
        gtk_box_append(GTK_BOX(box), icon_box);
        
        GtkWidget *label = gtk_label_new("");
        gtk_widget_add_css_class(label, "liquid-app-label");
        gtk_box_append(GTK_BOX(box), label);
        
        gtk_list_item_set_child(item, box);
    }), NULL);

    g_signal_connect(factory, "bind", G_CALLBACK(+[](GtkSignalListItemFactory *factory, GtkListItem *item) {
        GObject *obj = gtk_list_item_get_item(item);
        GtkWidget *box = gtk_list_item_get_child(item);
        GtkWidget *icon_box = gtk_widget_get_first_child(box);
        GtkWidget *icon = gtk_widget_get_first_child(icon_box);
        GtkWidget *label = gtk_widget_get_next_sibling(icon_box);
        
        const char *name = g_object_get_data(obj, "name");
        const char *icon_name = g_object_get_data(obj, "icon");
        
        gtk_image_set_from_icon_name(GTK_IMAGE(icon), icon_name);
        gtk_label_set_text(GTK_LABEL(label), name);
    }), NULL);

    GtkWidget *selection = gtk_single_selection_new(G_LIST_MODEL(self->store));
    self->grid_view = gtk_grid_view_new(GTK_SELECTION_MODEL(selection), factory);
    gtk_grid_view_set_max_columns(GTK_GRID_VIEW(self->grid_view), 2);
    gtk_grid_view_set_min_columns(GTK_GRID_VIEW(self->grid_view), 2);
    gtk_widget_set_vexpand(self->grid_view, TRUE);
    gtk_widget_add_css_class(self->grid_view, "liquid-app-grid-view");
    g_signal_connect(self->grid_view, "activate", G_CALLBACK(on_item_activated), self);

    GtkWidget *scrolled = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), self->grid_view);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_widget_set_vexpand(scrolled, TRUE);
    gtk_widget_set_margin_top(scrolled, 24);
    gtk_widget_set_margin_bottom(scrolled, 100);
    gtk_box_append(GTK_BOX(self), scrolled);
}

static void liquid_app_grid_class_init(LiquidAppGridClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-app-grid");
    signals[APP_ACTIVATED] = g_signal_new(
        "app-activated",
        G_OBJECT_CLASS_TYPE(klass),
        G_SIGNAL_RUN_LAST,
        0, NULL, NULL,
        g_cclosure_marshal_generic,
        G_TYPE_NONE, 1, G_TYPE_STRING
    );
}

GtkWidget *liquid_app_grid_new(void) {
    return g_object_new(LIQUID_APP_GRID_TYPE, NULL);
}