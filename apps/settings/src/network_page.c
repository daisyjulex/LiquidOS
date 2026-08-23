#include "network_page.h"

struct _LiquidNetworkPage {
    GtkWidget parent;
    GtkWidget *wifi_switch;
    GtkWidget *mobile_data_switch;
    GtkWidget *apn_entry;
};

G_DEFINE_TYPE(LiquidNetworkPage, liquid_network_page, GTK_TYPE_WIDGET)

static void liquid_network_page_init(LiquidNetworkPage *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    gtk_widget_add_css_class(GTK_WIDGET(self), "liquid-settings-page");

    GtkWidget *header = adw_header_bar_new();
    gtk_widget_add_css_class(header, "flat");
    adw_header_bar_set_title_widget(ADW_HEADER_BAR(header), gtk_label_new("Rede"));
    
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

    // WiFi
    GtkWidget *wifi_group = adw_preferences_group_new();
    adw_preferences_group_set_title(ADW_PREFERENCES_GROUP(wifi_group), "Wi-Fi");
    
    self->wifi_switch = gtk_switch_new();
    gtk_switch_set_active(GTK_SWITCH(self->wifi_switch), FALSE);
    GtkWidget *wifi_row = adw_action_row_new();
    adw_action_row_set_title(ADW_ACTION_ROW(wifi_row), "Wi-Fi");
    adw_action_row_set_subtitle(ADW_ACTION_ROW(wifi_row), "Ativar/desativar Wi-Fi");
    adw_action_row_add_suffix(ADW_ACTION_ROW(wifi_row), self->wifi_switch);
    adw_preferences_group_add(ADW_PREFERENCES_GROUP(wifi_group), wifi_row);
    
    GtkWidget *wifi_networks_row = adw_action_row_new();
    adw_action_row_set_title(ADW_ACTION_ROW(wifi_networks_row), "Redes disponíveis");
    adw_action_row_set_subtitle(ADW_ACTION_ROW(wifi_networks_row), "Gerenciar redes salvas");
    GtkWidget *wifi_arrow = gtk_image_new_from_icon_name("go-next-symbolic");
    adw_action_row_add_suffix(ADW_ACTION_ROW(wifi_networks_row), wifi_arrow);
    adw_preferences_group_add(ADW_PREFERENCES_GROUP(wifi_group), wifi_networks_row);
    
    gtk_box_append(GTK_BOX(content), wifi_group);

    // Mobile Data
    GtkWidget *mobile_group = adw_preferences_group_new();
    adw_preferences_group_set_title(ADW_PREFERENCES_GROUP(mobile_group), "Dados móveis");
    
    self->mobile_data_switch = gtk_switch_new();
    gtk_switch_set_active(GTK_SWITCH(self->mobile_data_switch), TRUE);
    GtkWidget *mobile_row = adw_action_row_new();
    adw_action_row_set_title(ADW_ACTION_ROW(mobile_row), "Dados móveis");
    adw_action_row_set_subtitle(ADW_ACTION_ROW(mobile_row), "Ativar/desativar dados móveis");
    adw_action_row_add_suffix(ADW_ACTION_ROW(mobile_row), self->mobile_data_switch);
    adw_preferences_group_add(ADW_PREFERENCES_GROUP(mobile_group), mobile_row);
    
    self->apn_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(self->apn_entry), "APN (ex: tim.br, vivo.com.br)");
    gtk_widget_add_css_class(self->apn_entry, "liquid-entry");
    GtkWidget *apn_row = adw_action_row_new();
    adw_action_row_set_title(ADW_ACTION_ROW(apn_row), "APN");
    adw_action_row_set_subtitle(ADW_ACTION_ROW(apn_row), "Nome do ponto de acesso");
    adw_action_row_add_suffix(ADW_ACTION_ROW(apn_row), self->apn_entry);
    gtk_widget_set_hexpand(self->apn_entry, TRUE);
    gtk_widget_set_size_request(self->apn_entry, 200, -1);
    adw_preferences_group_add(ADW_PREFERENCES_GROUP(mobile_group), apn_row);
    
    gtk_box_append(GTK_BOX(content), mobile_group);

    // Airplane mode
    GtkWidget *airplane_group = adw_preferences_group_new();
    adw_preferences_group_set_title(ADW_PREFERENCES_GROUP(airplane_group), "Modo avião");
    
    GtkWidget *airplane_switch = gtk_switch_new();
    GtkWidget *airplane_row = adw_action_row_new();
    adw_action_row_set_title(ADW_ACTION_ROW(airplane_row), "Modo avião");
    adw_action_row_set_subtitle(ADW_ACTION_ROW(airplane_row), "Desativar todas as conexões sem fio");
    adw_action_row_add_suffix(ADW_ACTION_ROW(airplane_row), airplane_switch);
    adw_preferences_group_add(ADW_PREFERENCES_GROUP(airplane_group), airplane_row);
    
    gtk_box_append(GTK_BOX(content), airplane_group);

    gtk_box_append(GTK_BOX(self), toolbar);
}

static void liquid_network_page_class_init(LiquidNetworkPageClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-network-page");
}

GtkWidget *liquid_network_page_new(void) {
    return g_object_new(LIQUID_NETWORK_PAGE_TYPE, NULL);
}