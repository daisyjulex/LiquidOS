#include "conversation_view.h"
#include "message_composer.h"

struct _LiquidConversationView {
    GtkWidget parent;
    LiquidMessagesWindow *window;
    GObject *current_conversation;
    GtkWidget *messages_list;
    GtkListStore *messages_store;
    GtkWidget *composer;
    bool is_new;
};

G_DEFINE_TYPE(LiquidConversationView, liquid_conversation_view, GTK_TYPE_WIDGET)

static void on_back_clicked(GtkButton *btn, LiquidConversationView *self) {
    g_signal_emit(self, signals[GO_BACK], 0);
}

static void on_send_clicked(GtkButton *btn, LiquidConversationView *self) {
    const char *text = liquid_message_composer_get_text(LIQUID_MESSAGE_COMPOSER(self->composer));
    if (text && *text) {
        // Add to messages
        GObject *msg = g_object_new(G_TYPE_OBJECT, NULL);
        g_object_set_data_full(msg, "text", g_strdup(text), g_free);
        g_object_set_data(msg, "outgoing", GINT_TO_POINTER(TRUE));
        g_object_set_data(msg, "time", g_strdup("Agora"));
        
        GtkTreeIter iter;
        gtk_list_store_append(self->messages_store, &iter);
        gtk_list_store_set(self->messages_store, &iter, 0, msg, -1);
        
        liquid_message_composer_clear(LIQUID_MESSAGE_COMPOSER(self->composer));
        
        // Scroll to bottom
        GtkWidget *last_item = gtk_list_view_get_item(GTK_LIST_VIEW(self->messages_list), 
            gtk_list_model_get_n_items(G_LIST_MODEL(self->messages_store)) - 1);
        if (last_item) gtk_list_view_scroll_to(GTK_LIST_VIEW(self->messages_list), 
            gtk_list_model_get_n_items(G_LIST_MODEL(self->messages_store)) - 1, 
            GTK_LIST_SCROLL_FOCUS, NULL);
    }
}

static void liquid_conversation_view_init(LiquidConversationView *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    gtk_widget_add_css_class(GTK_WIDGET(self), "liquid-conversation-view");
    
    // Header
    GtkWidget *header = adw_header_bar_new();
    gtk_widget_add_css_class(header, "flat");
    
    GtkWidget *back_btn = gtk_button_new_from_icon_name("go-previous-symbolic");
    gtk_widget_add_css_class(back_btn, "liquid-action");
    g_signal_connect(back_btn, "clicked", G_CALLBACK(on_back_clicked), self);
    adw_header_bar_pack_start(ADW_HEADER_BAR(header), back_btn);
    
    GtkWidget *title_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *name = gtk_label_new("");
    gtk_widget_add_css_class(name, "liquid-conv-title");
    GtkWidget *status = gtk_label_new("Online");
    gtk_widget_add_css_class(status, "liquid-conv-status");
    gtk_box_append(GTK_BOX(title_box), name);
    gtk_box_append(GTK_BOX(title_box), status);
    adw_header_bar_set_title_widget(ADW_HEADER_BAR(header), title_box);
    
    GtkWidget *call_btn = gtk_button_new_from_icon_name("call-start-symbolic");
    gtk_widget_add_css_class(call_btn, "liquid-action");
    adw_header_bar_pack_end(ADW_HEADER_BAR(header), call_btn);
    
    GtkWidget *toolbar = adw_toolbar_view_new();
    adw_toolbar_view_set_top_bars(ADW_TOOLBAR_VIEW(toolbar), header);
    gtk_box_append(GTK_BOX(self), toolbar);
    
    // Messages
    self->messages_store = gtk_list_store_new(1, G_TYPE_OBJECT);
    
    // Sample messages
    const char *sample_msgs[][3] = {
        {"Oi, tudo bem?", "false", "10:30"},
        {"Tudo ótimo! E com você?", "true", "10:31"},
        {"Também bem. Vamos almoçar junto?", "false", "10:32"},
        {"Topo! Que horas?", "true", "10:33"},
    };
    
    for (size_t i = 0; i < G_N_ELEMENTS(sample_msgs); i++) {
        GObject *msg = g_object_new(G_TYPE_OBJECT, NULL);
        g_object_set_data_full(msg, "text", g_strdup(sample_msgs[i][0]), g_free);
        g_object_set_data(msg, "outgoing", GINT_TO_POINTER(strcmp(sample_msgs[i][1], "true") == 0));
        g_object_set_data_full(msg, "time", g_strdup(sample_msgs[i][2]), g_free);
        gtk_list_store_append(self->messages_store, NULL);
    }
    
    GtkWidget *factory = gtk_signal_list_item_factory_new();
    g_signal_connect(factory, "setup", G_CALLBACK(+[](GtkSignalListItemFactory *factory, GtkListItem *item) {
        GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
        gtk_widget_add_css_class(box, "liquid-message-row");
        
        GtkWidget *bubble = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
        gtk_widget_add_css_class(bubble, "liquid-bubble");
        
        GtkWidget *text = gtk_label_new("");
        gtk_label_set_wrap(GTK_LABEL(text), TRUE);
        gtk_label_set_wrap_mode(GTK_LABEL(text), PANGO_WRAP_WORD_CHAR);
        gtk_widget_add_css_class(text, "liquid-message-text");
        
        GtkWidget *time = gtk_label_new("");
        gtk_widget_add_css_class(time, "liquid-message-time");
        
        gtk_box_append(GTK_BOX(bubble), text);
        gtk_box_append(GTK_BOX(bubble), time);
        gtk_box_append(GTK_BOX(box), bubble);
        
        gtk_list_item_set_child(item, box);
    }), NULL);
    
    g_signal_connect(factory, "bind", G_CALLBACK(+[](GtkSignalListItemFactory *factory, GtkListItem *item) {
        GObject *msg = gtk_list_item_get_item(item);
        GtkWidget *box = gtk_list_item_get_child(item);
        GtkWidget *bubble = gtk_widget_get_first_child(box);
        GtkWidget *text = gtk_widget_get_first_child(bubble);
        GtkWidget *time = gtk_widget_get_next_sibling(text);
        
        const char *text_str = g_object_get_data(msg, "text");
        bool outgoing = GPOINTER_TO_INT(g_object_get_data(msg, "outgoing"));
        const char *time_str = g_object_get_data(msg, "time");
        
        gtk_label_set_text(GTK_LABEL(text), text_str);
        gtk_label_set_text(GTK_LABEL(time), time_str);
        
        if (outgoing) {
            gtk_widget_set_halign(box, GTK_ALIGN_END);
            gtk_widget_set_halign(bubble, GTK_ALIGN_END);
            gtk_widget_add_css_class(bubble, "outgoing");
        } else {
            gtk_widget_set_halign(box, GTK_ALIGN_START);
            gtk_widget_set_halign(bubble, GTK_ALIGN_START);
            gtk_widget_remove_css_class(bubble, "outgoing");
        }
    }), NULL);
    
    GtkWidget *selection = gtk_no_selection_new(G_LIST_MODEL(self->messages_store));
    self->messages_list = gtk_list_view_new(GTK_SELECTION_MODEL(selection), factory);
    gtk_widget_set_vexpand(self->messages_list, TRUE);
    gtk_widget_add_css_class(self->messages_list, "liquid-messages-list");
    
    GtkWidget *scrolled = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), self->messages_list);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_widget_set_vexpand(scrolled, TRUE);
    adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(toolbar), scrolled);
    
    // Composer
    self->composer = liquid_message_composer_new(self);
    g_signal_connect(self->composer, "send", G_CALLBACK(on_send_clicked), self);
    gtk_box_append(GTK_BOX(self), self->composer);
}

static void liquid_conversation_view_class_init(LiquidConversationViewClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-conversation-view");
    signals[GO_BACK] = g_signal_new(
        "go-back",
        G_OBJECT_CLASS_TYPE(klass),
        G_SIGNAL_RUN_LAST,
        0, NULL, NULL,
        g_cclosure_marshal_generic,
        G_TYPE_NONE, 0
    );
}

GtkWidget *liquid_conversation_view_new(LiquidMessagesWindow *window) {
    LiquidConversationView *self = g_object_new(LIQUID_CONVERSATION_VIEW_TYPE, NULL);
    self->window = window;
    self->is_new = false;
    return GTK_WIDGET(self);
}

void liquid_conversation_view_load(LiquidConversationView *self, GObject *conversation) {
    self->current_conversation = conversation;
    self->is_new = false;
    
    const char *name = g_object_get_data(conversation, "name");
    GtkWidget *title = gtk_widget_get_first_child(
        gtk_widget_get_first_child(
            gtk_widget_get_first_child(
                gtk_widget_get_first_child(GTK_WIDGET(self))
            )
        )
    );
    // Simplified - would traverse properly in real code
}

void liquid_conversation_view_new_message(LiquidConversationView *self) {
    self->current_conversation = NULL;
    self->is_new = true;
    liquid_message_composer_clear(LIQUID_MESSAGE_COMPOSER(self->composer));
}