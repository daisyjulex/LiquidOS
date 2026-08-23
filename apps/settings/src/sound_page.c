#include "sound_page.h"

struct _LiquidSoundPage {
    GtkWidget parent;
    GtkWidget *volume_scale;
    GtkWidget *vibrate_switch;
    GtkWidget *ringtone_combo;
};

G_DEFINE_TYPE(LiquidSoundPage, liquid_sound_page, GTK_TYPE_WIDGET)

static void liquid_sound_page_init(LiquidSoundPage *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    gtk_widget_add_css_class(GTK_WIDGET(self), "liquid-settings-page");

    GtkWidget *header = adw_header_bar_new();
    gtk_widget_add_css_class(header, "flat");
    adw_header_bar_set_title_widget(ADW_HEADER_BAR(header), gtk_label_new("Som"));
    
    GtkWidget *toolbar = adw_toolbar_view_new();
    adw_toolbar_view_set_top_bars(ADW_TOOLBAR_VIEW(toolbar), header);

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

    // Volume
    GtkWidget *volume_group = adw_preferences_group_new();
    adw_preferences_group_set_title(ADW_PREFERENCES_GROUP(volume_group), "Volume");
    
    self->volume_scale = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 100, 1);
    gtk_scale_set_draw_value(GTK_SCALE(self->volume_scale), FALSE);
    gtk_widget_set_size_request(self->volume_scale, 200, -1);
    gtk_widget_set_hexpand(self->volume_scale, TRUE);
    GtkWidget *volume_row = adw_action_row_new();
    adw_action_row_set_title(ADW_ACTION_ROW(volume_row), "Volume de toque");
    adw_action_row_add_suffix(ADW_ACTION_ROW(volume_row), self->volume_scale);
    adw_preferences_group_add(ADW_PREFERENCES_GROUP(volume_group), volume_row);
    
    gtk_box_append(GTK_BOX(content), volume_group);

    // Vibration
    GtkWidget *vibrate_group = adw_preferences_group_new();
    adw_preferences_group_set_title(ADW_PREFERENCES_GROUP(vibrate_group), "Vibração");
    
    self->vibrate_switch = gtk_switch_new();
    gtk_switch_set_active(GTK_SWITCH(self->vibrate_switch), TRUE);
    GtkWidget *vibrate_row = adw_action_row_new();
    adw_action_row_set_title(ADW_ACTION_ROW(vibrate_row), "Vibrar ao tocar");
    adw_action_row_add_suffix(ADW_ACTION_ROW(vibrate_row), self->vibrate_switch);
    adw_preferences_group_add(ADW_PREFERENCES_GROUP(vibrate_group), vibrate_row);
    
    gtk_box_append(GTK_BOX(content), vibrate_group);

    // Ringtone
    GtkWidget *ringtone_group = adw_preferences_group_new();
    adw_preferences_group_set_title(ADW_PREFERENCES_GROUP(ringtone_group), "Toque");
    
    self->ringtone_combo = gtk_drop_down_new_from_strings((const char*[]){"Liquid Default", "Classic", "Minimal", "Silent", NULL});
    GtkWidget *ringtone_row = adw_action_row_new();
    adw_action_row_set_title(ADW_ACTION_ROW(ringtone_row), "Toque padrão");
    adw_action_row_add_suffix(ADW_ACTION_ROW(ringtone_row), self->ringtone_combo);
    adw_preferences_group_add(ADW_PREFERENCES_GROUP(ringtone_group), ringtone_row);
    
    gtk_box_append(GTK_BOX(content), ringtone_group);

    gtk_box_append(GTK_BOX(self), toolbar);
}

static void liquid_sound_page_class_init(LiquidSoundPageClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-sound-page");
}

GtkWidget *liquid_sound_page_new(void) {
    return g_object_new(LIQUID_SOUND_PAGE_TYPE, NULL);
}