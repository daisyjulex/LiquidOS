#include "display_page.h"

struct _LiquidDisplayPage {
    GtkWidget parent;
    GtkWidget *brightness_scale;
    GtkWidget *dark_mode_switch;
    GtkWidget *animation_switch;
    GtkWidget *animation_speed;
};

G_DEFINE_TYPE(LiquidDisplayPage, liquid_display_page, GTK_TYPE_WIDGET)

static void liquid_display_page_init(LiquidDisplayPage *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    gtk_widget_add_css_class(GTK_WIDGET(self), "liquid-settings-page");

    // Header
    GtkWidget *header = adw_header_bar_new();
    gtk_widget_add_css_class(header, "flat");
    adw_header_bar_set_title_widget(ADW_HEADER_BAR(header), gtk_label_new("Tela"));
    
    GtkWidget *toolbar = adw_toolbar_view_new();
    adw_toolbar_view_set_top_bars(ADW_TOOLBAR_VIEW(toolbar), header);
    gtk_box_append(GTK_BOX(self), toolbar);

    // Content
    GtkWidget *scrolled = gtk_scrolled_window_new();
    gtk_widget_set_vexpand(scrolled, TRUE);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(toolbar), scrolled);

    GtkWidget *content = gtk_box_new(GTK_ORIENTATION_VERTICAL, 24);
    gtk_widget_set_margin_top(content, 24);
    gtk_widget_set_margin_bottom(content, 24);
    gtk_widget_set_margin_start(content, 24);
    gtk_widget_set_margin_end(content, 24);
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), content);

    // Brightness
    GtkWidget *brightness_group = adw_preferences_group_new();
    adw_preferences_group_set_title(ADW_PREFERENCES_GROUP(brightness_group), "Brilho");
    
    GtkWidget *brightness_row = adw_action_row_new();
    adw_action_row_set_title(ADW_ACTION_ROW(brightness_row), "Nível de brilho");
    adw_action_row_set_subtitle(ADW_ACTION_ROW(brightness_row), "Ajuste o brilho da tela");
    
    self->brightness_scale = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 100, 1);
    gtk_scale_set_draw_value(GTK_SCALE(self->brightness_scale), FALSE);
    gtk_widget_set_size_request(self->brightness_scale, 200, -1);
    gtk_widget_set_hexpand(self->brightness_scale, TRUE);
    adw_action_row_add_suffix(ADW_ACTION_ROW(brightness_row), self->brightness_scale);
    gtk_widget_set_halign(self->brightness_scale, GTK_ALIGN_END);
    
    adw_preferences_group_add(ADW_PREFERENCES_GROUP(brightness_group), brightness_row);
    gtk_box_append(GTK_BOX(content), brightness_group);

    // Appearance
    GtkWidget *appearance_group = adw_preferences_group_new();
    adw_preferences_group_set_title(ADW_PREFERENCES_GROUP(appearance_group), "Aparência");
    
    self->dark_mode_switch = gtk_switch_new();
    gtk_switch_set_active(GTK_SWITCH(self->dark_mode_switch), TRUE);
    GtkWidget *dark_mode_row = adw_action_row_new();
    adw_action_row_set_title(ADW_ACTION_ROW(dark_mode_row), "Modo escuro");
    adw_action_row_set_subtitle(ADW_ACTION_ROW(dark_mode_row), "Usar tema escuro em todo o sistema");
    adw_action_row_add_suffix(ADW_ACTION_ROW(dark_mode_row), self->dark_mode_switch);
    adw_preferences_group_add(ADW_PREFERENCES_GROUP(appearance_group), dark_mode_row);
    
    gtk_box_append(GTK_BOX(content), appearance_group);

    // Animations
    GtkWidget *anim_group = adw_preferences_group_new();
    adw_preferences_group_set_title(ADW_PREFERENCES_GROUP(anim_group), "Animações");
    
    self->animation_switch = gtk_switch_new();
    gtk_switch_set_active(GTK_SWITCH(self->animation_switch), TRUE);
    GtkWidget *anim_row = adw_action_row_new();
    adw_action_row_set_title(ADW_ACTION_ROW(anim_row), "Ativar animações");
    adw_action_row_set_subtitle(ADW_ACTION_ROW(anim_row), "Animações fluidas na interface");
    adw_action_row_add_suffix(ADW_ACTION_ROW(anim_row), self->animation_switch);
    adw_preferences_group_add(ADW_PREFERENCES_GROUP(anim_group), anim_row);
    
    self->animation_speed = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0.5, 2.0, 0.1);
    gtk_scale_set_draw_value(GTK_SCALE(self->animation_speed), TRUE);
    gtk_widget_set_size_request(self->animation_speed, 200, -1);
    GtkWidget *speed_row = adw_action_row_new();
    adw_action_row_set_title(ADW_ACTION_ROW(speed_row), "Velocidade");
    adw_action_row_set_subtitle(ADW_ACTION_ROW(speed_row), "Velocidade das animações (0.5x - 2.0x)");
    adw_action_row_add_suffix(ADW_ACTION_ROW(speed_row), self->animation_speed);
    gtk_widget_set_hexpand(self->animation_speed, TRUE);
    adw_preferences_group_add(ADW_PREFERENCES_GROUP(anim_group), speed_row);
    
    gtk_box_append(GTK_BOX(content), anim_group);
}

static void liquid_display_page_class_init(LiquidDisplayPageClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-display-page");
}

GtkWidget *liquid_display_page_new(void) {
    return g_object_new(LIQUID_DISPLAY_PAGE_TYPE, NULL);
}