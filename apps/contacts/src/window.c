#include "window.h"
#include "contact_list.h"
#include "contact_detail.h"

struct _LiquidContactsWindow {
    GtkApplicationWindow parent;
    GtkWidget *main_stack;
    GtkWidget *list_view;
    GtkWidget *detail_view;
    GtkWidget *header_bar;
    GtkWidget *search_entry;
    GtkWidget *add_btn;
};

G_DEFINE_TYPE(LiquidContactsWindow, liquid_contacts_window, GTK_TYPE_APPLICATION_WINDOW)

static void on_search_changed(GtkSearchEntry *entry, LiquidContactsWindow *self) {
    const char *text = gtk_editable_get_text(GTK_EDITABLE(entry));
    liquid_contact_list_filter(LIQUID_CONTACT_LIST(self->list_view), text);
}

static void on_add_clicked(GtkButton *btn, LiquidContactsWindow *self) {
    liquid_contact_detail_new_contact(LIQUID_CONTACT_DETAIL(self->detail_view));
    gtk_stack_set_visible_child(GTK_STACK(self->main_stack), self->detail_view);
    gtk_widget_grab_focus(self->detail_view);
}

static void on_contact_selected(LiquidContactList *list, GObject *contact, LiquidContactsWindow *self) {
    liquid_contact_detail_load(LIQUID_CONTACT_DETAIL(self->detail_view), contact);
    gtk_stack_set_visible_child(GTK_STACK(self->main_stack), self->detail_view);
}

static void on_back_to_list(LiquidContactsWindow *self) {
    gtk_stack_set_visible_child(GTK_STACK(self->main_stack), self->list_view);
}

static void liquid_contacts_window_init(LiquidContactsWindow *self) {
    gtk_widget_set_size_request(GTK_WIDGET(self), 360, 720);
    gtk_window_set_default_size(GTK_WINDOW(self), 360, 720);
    gtk_window_set_resizable(GTK_WINDOW(self), FALSE);
    gtk_window_set_decorated(GTK_WINDOW(self), FALSE);

    self->main_stack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(self->main_stack), GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT_RIGHT);
    gtk_stack_set_transition_duration(GTK_STACK(self->main_stack), 300);
    
    self->list_view = liquid_contact_list_new(self);
    self->detail_view = liquid_contact_detail_new(self);
    
    gtk_stack_add_named(GTK_STACK(self->main_stack), self->list_view, "list");
    gtk_stack_add_named(GTK_STACK(self->main_stack), self->detail_view, "detail");
    
    // Header
    self->header_bar = adw_header_bar_new();
    gtk_widget_add_css_class(self->header_bar, "flat");
    
    self->search_entry = gtk_search_entry_new();
    gtk_search_entry_set_placeholder_text(GTK_SEARCH_ENTRY(self->search_entry), "Buscar contatos...");
    gtk_widget_set_hexpand(self->search_entry, TRUE);
    gtk_widget_add_css_class(self->search_entry, "liquid-search");
    g_signal_connect(self->search_entry, "search-changed", G_CALLBACK(on_search_changed), self);
    adw_header_bar_set_title_widget(ADW_HEADER_BAR(self->header_bar), self->search_entry);
    
    self->add_btn = gtk_button_new_from_icon_name("list-add-symbolic");
    gtk_widget_add_css_class(self->add_btn, "liquid-action");
    g_signal_connect(self->add_btn, "clicked", G_CALLBACK(on_add_clicked), self);
    adw_header_bar_pack_end(ADW_HEADER_BAR(self->header_bar), self->add_btn);
    
    GtkWidget *toolbar = adw_toolbar_view_new();
    adw_toolbar_view_set_top_bars(ADW_TOOLBAR_VIEW(toolbar), self->header_bar);
    adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(toolbar), self->main_stack);
    gtk_window_set_child(GTK_WINDOW(self), toolbar);
    
    g_signal_connect_swapped(self->detail_view, "go-back", G_CALLBACK(on_back_to_list), self);
    g_signal_connect(self->list_view, "contact-selected", G_CALLBACK(on_contact_selected), self);
    
    gtk_stack_set_visible_child_name(GTK_STACK(self->main_stack), "list");
}

static void liquid_contacts_window_class_init(LiquidContactsWindowClass *klass) {
}

GtkWindow *liquid_contacts_window_new(LiquidContactsApplication *app) {
    return g_object_new(LIQUID_CONTACTS_WINDOW_TYPE, "application", app, NULL);
}