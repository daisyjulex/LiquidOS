#include "window.h"
#include "display_page.h"
#include "sound_page.h"
#include "network_page.h"
#include "about_page.h"

struct _LiquidSettingsWindow {
    GtkApplicationWindow parent;
    GtkWidget *main_stack;
    GtkWidget *sidebar;
    GtkWidget *content_stack;
};

G_DEFINE_TYPE(LiquidSettingsWindow, liquid_settings_window, GTK_TYPE_APPLICATION_WINDOW)

static void on_row_selected(GtkListBox *box, GtkListBoxRow *row, LiquidSettingsWindow *self) {
    if (!row) return;
    int index = gtk_list_box_row_get_index(row);
    const char *pages[] = {"display", "sound", "network", "about"};
    if (index >= 0 && index < 4) {
        gtk_stack_set_visible_child_name(GTK_STACK(self->content_stack), pages[index]);
    }
}

static void liquid_settings_window_init(LiquidSettingsWindow *self) {
    gtk_widget_set_size_request(GTK_WIDGET(self), 360, 720);
    gtk_window_set_default_size(GTK_WINDOW(self), 360, 720);
    gtk_window_set_resizable(GTK_WINDOW(self), FALSE);
    gtk_window_set_decorated(GTK_WINDOW(self), FALSE);

    // Main layout - sidebar + content
    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_window_set_child(GTK_WINDOW(self), main_box);

    // Sidebar
    self->sidebar = gtk_list_box_new();
    gtk_widget_set_size_request(self->sidebar, 200, -1);
    gtk_widget_add_css_class(self->sidebar, "liquid-settings-sidebar");
    gtk_list_box_set_selection_mode(GTK_LIST_BOX(self->sidebar), GTK_SELECTION_SINGLE);
    g_signal_connect(self->sidebar, "row-selected", G_CALLBACK(on_row_selected), self);

    struct { const char *name; const char *icon; const char *page; } items[] = {
        {"Tela", "display-symbolic", "display"},
        {"Som", "audio-volume-high-symbolic", "sound"},
        {"Rede", "network-wireless-symbolic", "network"},
        {"Sobre", "help-about-symbolic", "about"},
    };

    for (size_t i = 0; i < G_N_ELEMENTS(items); i++) {
        GtkWidget *row = gtk_list_box_row_new();
        gtk_widget_add_css_class(row, "liquid-settings-row");
        
        GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
        gtk_widget_set_margin_top(box, 12);
        gtk_widget_set_margin_bottom(box, 12);
        gtk_widget_set_margin_start(box, 16);
        gtk_widget_set_margin_end(box, 16);
        
        GtkWidget *icon = gtk_image_new_from_icon_name(items[i].icon);
        gtk_widget_set_size_request(icon, 24, 24);
        gtk_widget_add_css_class(icon, "liquid-settings-icon");
        
        GtkWidget *label = gtk_label_new(items[i].name);
        gtk_widget_add_css_class(label, "liquid-settings-label");
        
        gtk_box_append(GTK_BOX(box), icon);
        gtk_box_append(GTK_BOX(box), label);
        gtk_list_box_row_set_child(GTK_LIST_BOX_ROW(row), box);
        gtk_list_box_append(GTK_LIST_BOX(self->sidebar), row);
    }
    gtk_list_box_select_row(GTK_LIST_BOX(self->sidebar), gtk_list_box_get_row_at_index(GTK_LIST_BOX(self->sidebar), 0));

    // Content stack
    self->content_stack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(self->content_stack), GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT_RIGHT);
    gtk_stack_set_transition_duration(GTK_STACK(self->content_stack), 200);
    gtk_widget_set_hexpand(self->content_stack, TRUE);
    gtk_widget_set_vexpand(self->content_stack, TRUE);

    GtkWidget *display_page = liquid_display_page_new();
    GtkWidget *sound_page = liquid_sound_page_new();
    GtkWidget *network_page = liquid_network_page_new();
    GtkWidget *about_page = liquid_about_page_new();

    gtk_stack_add_named(GTK_STACK(self->content_stack), display_page, "display");
    gtk_stack_add_named(GTK_STACK(self->content_stack), sound_page, "sound");
    gtk_stack_add_named(GTK_STACK(self->content_stack), network_page, "network");
    gtk_stack_add_named(GTK_STACK(self->content_stack), about_page, "about");

    // Layout
    GtkWidget *sidebar_scrolled = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(sidebar_scrolled), self->sidebar);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(sidebar_scrolled), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);

    GtkWidget *content_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_box_append(GTK_BOX(content_box), self->content_stack);

    gtk_box_append(GTK_BOX(main_box), sidebar_scrolled);
    gtk_box_append(GTK_BOX(main_box), content_box);
}

static void liquid_settings_window_class_init(LiquidSettingsWindowClass *klass) {
}

GtkWindow *liquid_settings_window_new(LiquidSettingsApplication *app) {
    return g_object_new(LIQUID_SETTINGS_WINDOW_TYPE, "application", app, NULL);
}