#include "quick_settings.h"

struct _LiquidQuickSettings {
    GtkWidget parent;
    GtkWidget *wifi_tile;
    GtkWidget *bluetooth_tile;
    GtkWidget *mobile_data_tile;
    GtkWidget *airplane_tile;
    GtkWidget *brightness_scale;
    GtkWidget *volume_scale;
};

G_DEFINE_TYPE(LiquidQuickSettings, liquid_quick_settings, GTK_TYPE_WIDGET)

static void on_tile_clicked(GtkButton *btn, LiquidQuickSettings *self) {
    bool active = gtk_widget_has_css_class(GTK_WIDGET(btn), "active");
    if (active) {
        gtk_widget_remove_css_class(GTK_WIDGET(btn), "active");
    } else {
        gtk_widget_add_css_class(GTK_WIDGET(btn), "active");
    }
}

static GtkWidget *create_tile(const char *icon_name, const char *label, bool active, LiquidQuickSettings *self) {
    GtkWidget *btn = gtk_button_new();
    gtk_widget_add_css_class(btn, "liquid-qs-tile");
    if (active) gtk_widget_add_css_class(btn, "active");
    g_signal_connect(btn, "clicked", G_CALLBACK(on_tile_clicked), self);
    
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_margin_top(box, 16);
    gtk_widget_set_margin_bottom(box, 16);
    gtk_widget_set_margin_start(box, 16);
    gtk_widget_set_margin_end(box, 16);
    
    GtkWidget *icon = gtk_image_new_from_icon_name(icon_name);
    gtk_widget_set_size_request(icon, 32, 32);
    gtk_widget_add_css_class(icon, "liquid-qs-icon");
    
    GtkWidget *lbl = gtk_label_new(label);
    gtk_widget_add_css_class(lbl, "liquid-qs-label");
    
    gtk_box_append(GTK_BOX(box), icon);
    gtk_box_append(GTK_BOX(box), lbl);
    gtk_button_set_child(GTK_BUTTON(btn), box);
    
    return btn;
}

static void liquid_quick_settings_init(LiquidQuickSettings *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    gtk_widget_add_css_class(GTK_WIDGET(self), "liquid-quick-settings");
    gtk_widget_set_margin_top(GTK_WIDGET(self), 48);
    gtk_widget_set_margin_start(GTK_WIDGET(self), 16);
    gtk_widget_set_margin_end(GTK_WIDGET(self), 16);

    // Tiles grid
    GtkWidget *tiles_grid = gtk_grid_new();
    gtk_grid_set_row_homogeneous(GTK_GRID(tiles_grid), TRUE);
    gtk_grid_set_column_homogeneous(GTK_GRID(tiles_grid), TRUE);
    gtk_grid_set_row_spacing(GTK_GRID(tiles_grid), 12);
    gtk_grid_set_column_spacing(GTK_GRID(tiles_grid), 12);
    
    self->wifi_tile = create_tile("network-wireless-symbolic", "Wi-Fi", false, self);
    self->bluetooth_tile = create_tile("bluetooth-symbolic", "Bluetooth", false, self);
    self->mobile_data_tile = create_tile("network-cellular-symbolic", "Dados", true, self);
    self->airplane_tile = create_tile("airplane-mode-symbolic", "Avião", false, self);
    
    gtk_grid_attach(GTK_GRID(tiles_grid), self->wifi_tile, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(tiles_grid), self->bluetooth_tile, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(tiles_grid), self->mobile_data_tile, 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(tiles_grid), self->airplane_tile, 1, 1, 1, 1);
    
    gtk_box_append(GTK_BOX(self), tiles_grid);

    // Sliders
    GtkWidget *sliders = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_widget_set_margin_top(sliders, 24);
    gtk_widget_set_margin_bottom(sliders, 24);
    gtk_widget_set_margin_start(sliders, 16);
    gtk_widget_set_margin_end(sliders, 16);
    
    // Brightness
    GtkWidget *brightness_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    GtkWidget *brightness_label = gtk_label_new("Brilho");
    gtk_widget_add_css_class(brightness_label, "liquid-qs-slider-label");
    gtk_widget_set_halign(brightness_label, GTK_ALIGN_START);
    
    self->brightness_scale = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 100, 1);
    gtk_scale_set_draw_value(GTK_SCALE(self->brightness_scale), FALSE);
    gtk_widget_set_hexpand(self->brightness_scale, TRUE);
    gtk_widget_add_css_class(self->brightness_scale, "liquid-qs-scale");
    gtk_range_set_value(GTK_RANGE(self->brightness_scale), 70);
    
    gtk_box_append(GTK_BOX(brightness_box), brightness_label);
    gtk_box_append(GTK_BOX(brightness_box), self->brightness_scale);
    gtk_box_append(GTK_BOX(sliders), brightness_box);
    
    // Volume
    GtkWidget *volume_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    GtkWidget *volume_label = gtk_label_new("Volume");
    gtk_widget_add_css_class(volume_label, "liquid-qs-slider-label");
    gtk_widget_set_halign(volume_label, GTK_ALIGN_START);
    
    self->volume_scale = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 100, 1);
    gtk_scale_set_draw_value(GTK_SCALE(self->volume_scale), FALSE);
    gtk_widget_set_hexpand(self->volume_scale, TRUE);
    gtk_widget_add_css_class(self->volume_scale, "liquid-qs-scale");
    gtk_range_set_value(GTK_RANGE(self->volume_scale), 50);
    
    gtk_box_append(GTK_BOX(volume_box), volume_label);
    gtk_box_append(GTK_BOX(volume_box), self->volume_scale);
    gtk_box_append(GTK_BOX(sliders), volume_box);
    
    gtk_box_append(GTK_BOX(self), sliders);

    // Settings button
    GtkWidget *settings_btn = gtk_button_new_with_label("Configurações");
    gtk_widget_add_css_class(settings_btn, "liquid-qs-settings-btn");
    gtk_widget_set_halign(settings_btn, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_top(settings_btn, 16);
    gtk_widget_set_margin_bottom(settings_btn, 24);
    gtk_box_append(GTK_BOX(self), settings_btn);
}

static void liquid_quick_settings_class_init(LiquidQuickSettingsClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-quick-settings");
}

GtkWidget *liquid_quick_settings_new(void) {
    return g_object_new(LIQUID_QUICK_SETTINGS_TYPE, NULL);
}