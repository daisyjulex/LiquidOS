#include "dialer.h"
#include <string.h>

struct _LiquidDialer {
    GtkWidget parent;
    LiquidPhoneWindow *window;
    GtkWidget *number_entry;
    GtkWidget *number_label;
    GtkWidget *backspace_btn;
    GtkWidget *call_btn;
    GtkWidget *keypad_grid;
    char number[64];
    int number_len;
};

G_DEFINE_TYPE(LiquidDialer, liquid_dialer, GTK_TYPE_WIDGET)

static void on_digit_clicked(GtkButton *btn, LiquidDialer *self) {
    const char *label = gtk_button_get_label(btn);
    if (self->number_len < 63) {
        self->number[self->number_len++] = label[0];
        self->number[self->number_len] = '\0';
        gtk_editable_set_text(GTK_EDITABLE(self->number_entry), self->number);
        
        // Liquid animation on button
        gtk_widget_add_css_class(GTK_WIDGET(btn), "liquid-pressed");
        g_timeout_add(150, (GSourceFunc)gtk_widget_remove_css_class, GTK_WIDGET(btn));
    }
}

static void on_backspace_clicked(GtkButton *btn, LiquidDialer *self) {
    if (self->number_len > 0) {
        self->number[--self->number_len] = '\0';
        gtk_editable_set_text(GTK_EDITABLE(self->number_entry), self->number);
    }
}

static void on_call_clicked(GtkButton *btn, LiquidDialer *self) {
    if (self->number_len > 0) {
        liquid_call_ui_set_number(LIQUID_CALL_UI(self->window->call_ui), self->number);
        liquid_phone_window_show_call(self->window);
    }
}

static void on_entry_changed(GtkEditable *editable, LiquidDialer *self) {
    const char *text = gtk_editable_get_text(editable);
    g_strlcpy(self->number, text, sizeof(self->number));
    self->number_len = strlen(self->number);
    gtk_widget_set_sensitive(self->call_btn, self->number_len > 0);
    gtk_widget_set_sensitive(self->backspace_btn, self->number_len > 0);
}

static void liquid_dialer_init(LiquidDialer *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    
    // Number display
    GtkWidget *number_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_valign(number_box, GTK_ALIGN_CENTER);
    gtk_widget_set_halign(number_box, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_top(number_box, 48);
    gtk_widget_set_margin_bottom(number_box, 24);
    
    self->number_label = gtk_label_new("Número");
    gtk_widget_add_css_class(self->number_label, "dim-label");
    gtk_widget_add_css_class(self->number_label, "liquid-text");
    
    self->number_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(self->number_entry), "Digite o número");
    gtk_editable_set_editable(GTK_EDITABLE(self->number_entry), FALSE);
    gtk_widget_set_hexpand(self->number_entry, TRUE);
    gtk_widget_set_halign(self->number_entry, GTK_ALIGN_CENTER);
    gtk_widget_set_width_request(self->number_entry, 280);
    gtk_widget_add_css_class(self->number_entry, "liquid-entry");
    g_signal_connect(self->number_entry, "changed", G_CALLBACK(on_entry_changed), self);
    
    gtk_box_append(GTK_BOX(number_box), self->number_label);
    gtk_box_append(GTK_BOX(number_box), self->number_entry);
    gtk_box_append(GTK_BOX(self), number_box);
    
    // Keypad
    self->keypad_grid = gtk_grid_new();
    gtk_grid_set_row_homogeneous(GTK_GRID(self->keypad_grid), TRUE);
    gtk_grid_set_column_homogeneous(GTK_GRID(self->keypad_grid), TRUE);
    gtk_widget_set_margin_start(self->keypad_grid, 24);
    gtk_widget_set_margin_end(self->keypad_grid, 24);
    gtk_widget_set_margin_bottom(self->keypad_grid, 24);
    gtk_widget_set_vexpand(self->keypad_grid, TRUE);
    gtk_widget_add_css_class(self->keypad_grid, "liquid-keypad");
    
    const char *keys[4][3] = {
        {"1", "2", "3"},
        {"4", "5", "6"},
        {"7", "8", "9"},
        {"*", "0", "#"},
    };
    
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 3; col++) {
            GtkWidget *btn = gtk_button_new_with_label(keys[row][col]);
            gtk_widget_add_css_class(btn, "liquid-key");
            gtk_widget_set_size_request(btn, 80, 80);
            g_signal_connect(btn, "clicked", G_CALLBACK(on_digit_clicked), self);
            gtk_grid_attach(GTK_GRID(self->keypad_grid), btn, col, row, 1, 1);
        }
    }
    gtk_box_append(GTK_BOX(self), self->keypad_grid);
    
    // Action buttons
    GtkWidget *actions = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 24);
    gtk_widget_set_halign(actions, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_bottom(actions, 32);
    
    self->backspace_btn = gtk_button_new_from_icon_name("edit-delete-symbolic");
    gtk_widget_add_css_class(self->backspace_btn, "liquid-action");
    gtk_widget_set_size_request(self->backspace_btn, 56, 56);
    gtk_widget_set_sensitive(self->backspace_btn, FALSE);
    g_signal_connect(self->backspace_btn, "clicked", G_CALLBACK(on_backspace_clicked), self);
    
    self->call_btn = gtk_button_new_with_label("Ligar");
    gtk_widget_add_css_class(self->call_btn, "liquid-action");
    gtk_widget_add_css_class(self->call_btn, "suggested-action");
    gtk_widget_set_size_request(self->call_btn, 56, 56);
    gtk_widget_set_sensitive(self->call_btn, FALSE);
    g_signal_connect(self->call_btn, "clicked", G_CALLBACK(on_call_clicked), self);
    
    gtk_box_append(GTK_BOX(actions), self->backspace_btn);
    gtk_box_append(GTK_BOX(actions), self->call_btn);
    gtk_box_append(GTK_BOX(self), actions);
}

static void liquid_dialer_class_init(LiquidDialerClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-dialer");
}

GtkWidget *liquid_dialer_new(LiquidPhoneWindow *window) {
    LiquidDialer *self = g_object_new(LIQUID_DIALER_TYPE, NULL);
    self->window = window;
    self->number_len = 0;
    self->number[0] = '\0';
    return GTK_WIDGET(self);
}

const char *liquid_dialer_get_number(LiquidDialer *self) {
    return self->number;
}

void liquid_dialer_clear(LiquidDialer *self) {
    self->number_len = 0;
    self->number[0] = '\0';
    gtk_editable_set_text(GTK_EDITABLE(self->number_entry), "");
}