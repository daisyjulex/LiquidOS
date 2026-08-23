#include "about_page.h"

struct _LiquidAboutPage {
    GtkWidget parent;
};

G_DEFINE_TYPE(LiquidAboutPage, liquid_about_page, GTK_TYPE_WIDGET)

static void liquid_about_page_init(LiquidAboutPage *self) {
    gtk_widget_set_layout_manager(GTK_WIDGET(self), gtk_box_layout_new(GTK_ORIENTATION_VERTICAL, 0));
    gtk_widget_add_css_class(GTK_WIDGET(self), "liquid-settings-page");

    GtkWidget *header = adw_header_bar_new();
    gtk_widget_add_css_class(header, "flat");
    adw_header_bar_set_title_widget(ADW_HEADER_BAR(header), gtk_label_new("Sobre"));
    
    GtkWidget *toolbar = adw_toolbar_view_new();
    adw_toolbar_view_set_top_bars(ADW_TOOLBAR_VIEW(toolbar), header);

    GtkWidget *scrolled = gtk_scrolled_window_new();
    gtk_widget_set_vexpand(scrolled, TRUE);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(toolbar), scrolled);

    GtkWidget *content = gtk_box_new(GTK_ORIENTATION_VERTICAL, 24);
    gtk_widget_set_margin_top(content, 48);
    gtk_widget_set_margin_bottom(content, 48);
    gtk_widget_set_margin_start(content, 24);
    gtk_widget_set_margin_end(content, 24);
    gtk_widget_set_halign(content, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(content, GTK_ALIGN_CENTER);
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), content);

    // Logo/Brand
    GtkWidget *logo = gtk_image_new_from_icon_name("liquid-logo-symbolic");
    gtk_widget_set_size_request(logo, 96, 96);
    gtk_widget_add_css_class(logo, "liquid-about-logo");
    gtk_box_append(GTK_BOX(content), logo);

    GtkWidget *name = gtk_label_new("LiquidOS");
    gtk_widget_add_css_class(name, "liquid-title-large");
    gtk_widget_add_css_class(name, "liquid-about-name");
    gtk_box_append(GTK_BOX(content), name);

    GtkWidget *version = gtk_label_new("Versão 0.1.0");
    gtk_widget_add_css_class(version, "liquid-subtitle");
    gtk_box_append(GTK_BOX(content), version);

    GtkWidget *desc = gtk_label_new("SO móvel minimalista com animações fluidas.\nApenas o essencial: Ligações, Contatos, Mensagens.");
    gtk_label_set_justify(GTK_LABEL(desc), GTK_JUSTIFY_CENTER);
    gtk_widget_add_css_class(desc, "liquid-about-desc");
    gtk_box_append(GTK_BOX(content), desc);

    // Links
    GtkWidget *links = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(links, 24);
    
    GtkWidget *github = gtk_link_button_new("https://github.com/liquidos");
    gtk_link_button_set_label(GTK_LINK_BUTTON(github), "Código fonte no GitHub");
    gtk_widget_add_css_class(github, "liquid-link");
    
    GtkWidget *website = gtk_link_button_new("https://liquidos.org");
    gtk_link_button_set_label(GTK_LINK_BUTTON(website), "liquidos.org");
    gtk_widget_add_css_class(website, "liquid-link");
    
    GtkWidget *license = gtk_link_button_new("https://www.gnu.org/licenses/gpl-3.0.html");
    gtk_link_button_set_label(GTK_LINK_BUTTON(license), "Licença GPL-3.0");
    gtk_widget_add_css_class(license, "liquid-link");
    
    gtk_box_append(GTK_BOX(links), github);
    gtk_box_append(GTK_BOX(links), website);
    gtk_box_append(GTK_BOX(links), license);
    gtk_box_append(GTK_BOX(content), links);

    // Legal
    GtkWidget *legal = gtk_label_new("© 2026 LiquidOS Team\nSoftware livre - sem rastreamento, sem anúncios, sem bloat.");
    gtk_label_set_justify(GTK_LABEL(legal), GTK_JUSTIFY_CENTER);
    gtk_widget_add_css_class(legal, "liquid-legal");
    gtk_widget_set_margin_top(legal, 24);
    gtk_box_append(GTK_BOX(content), legal);

    gtk_box_append(GTK_BOX(self), toolbar);
}

static void liquid_about_page_class_init(LiquidAboutPageClass *klass) {
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-about-page");
}

GtkWidget *liquid_about_page_new(void) {
    return g_object_new(LIQUID_ABOUT_PAGE_TYPE, NULL);
}