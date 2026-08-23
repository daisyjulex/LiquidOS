#include "window.h"
#include "conversation_list.h"
#include "conversation_view.h"

struct _LiquidMessagesWindow {
    GtkApplicationWindow parent;
    GtkWidget *main_stack;
    GtkWidget *list_view;
    GtkWidget *conversation_view;
    GtkWidget *header_bar;
    GtkWidget *search_entry;
    GtkWidget *compose_btn;
};

G_DEFINE_TYPE(LiquidMessagesWindow, liquid_messages_window, GTK_TYPE_APPLICATION_WINDOW)

static void on_search_changed(GtkSearchEntry *entry, LiquidMessagesWindow *self) {
    const char *text = gtk_editable_get_text(GTK_EDITABLE(entry));
    liquid_conversation_list_filter(LIQUID_CONVERSATION_LIST(self->list_view), text);
}

static void on_compose_clicked(GtkButton *btn, LiquidMessagesWindow *self) {
    liquid_conversation_view_new_message(LIQUID_CONVERSATION_VIEW(self->conversation_view));
    gtk_stack_set_visible_child(GTK_STACK(self->main_stack), self->conversation_view);
}

static void on_conversation_selected(LiquidConversationList *list, GObject *conv, LiquidMessagesWindow *self) {
    liquid_conversation_view_load(LIQUID_CONVERSATION_VIEW(self->conversation_view), conv);
    gtk_stack_set_visible_child(GTK_STACK(self->main_stack), self->conversation_view);
}

static void on_back_to_list(LiquidMessagesWindow *self) {
    gtk_stack_set_visible_child(GTK_STACK(self->main_stack), self->list_view);
}

static void liquid_messages_window_init(LiquidMessagesWindow *self) {
    gtk_widget_set_size_request(GTK_WIDGET(self), 360, 720);
    gtk_window_set_default_size(GTK_WINDOW(self), 360, 720);
    gtk_window_set_resizable(GTK_WINDOW(self), FALSE);
    gtk_window_set_decorated(GTK_WINDOW(self), FALSE);

    self->main_stack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(self->main_stack), GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT_RIGHT);
    gtk_stack_set_transition_duration(GTK_STACK(self->main_stack), 300);
    
    self->list_view = liquid_conversation_list_new(self);
    self->conversation_view = liquid_conversation_view_new(self);
    
    gtk_stack_add_named(GTK_STACK(self->main_stack), self->list_view, "list");
    gtk_stack_add_named(GTK_STACK(self->main_stack), self->conversation_view, "conversation");
    
    // Header
    self->header_bar = adw_header_bar_new();
    gtk_widget_add_css_class(self->header_bar, "flat");
    
    self->search_entry = gtk_search_entry_new();
    gtk_search_entry_set_placeholder_text(GTK_SEARCH_ENTRY(self->search_entry), "Buscar mensagens...");
    gtk_widget_set_hexpand(self->search_entry, TRUE);
    gtk_widget_add_css_class(self->search_entry, "liquid-search");
    g_signal_connect(self->search_entry, "search-changed", G_CALLBACK(on_search_changed), self);
    adw_header_bar_set_title_widget(ADW_HEADER_BAR(self->header_bar), self->search_entry);
    
    self->compose_btn = gtk_button_new_from_icon_name("document-new-symbolic");
    gtk_widget_add_css_class(self->compose_btn, "liquid-action");
    g_signal_connect(self->compose_btn, "clicked", G_CALLBACK(on_compose_clicked), self);
    adw_header_bar_pack_end(ADW_HEADER_BAR(self->header_bar), self->compose_btn);
    
    GtkWidget *toolbar = adw_toolbar_view_new();
    adw_toolbar_view_set_top_bars(ADW_TOOLBAR_VIEW(toolbar), self->header_bar);
    adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(toolbar), self->main_stack);
    gtk_window_set_child(GTK_WINDOW(self), toolbar);
    
    g_signal_connect_swapped(self->conversation_view, "go-back", G_CALLBACK(on_back_to_list), self);
    g_signal_connect(self->list_view, "conversation-selected", G_CALLBACK(on_conversation_selected), self);
    
    gtk_stack_set_visible_child_name(GTK_STACK(self->main_stack), "list");
}

static void liquid_messages_window_class_init(LiquidMessagesWindowClass *klass) {
}

GtkWindow *liquid_messages_window_new(LiquidMessagesApplication *app) {
    return g_object_new(LIQUID_MESSAGES_WINDOW_TYPE, "application", app, NULL);
}