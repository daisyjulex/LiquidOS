#include "window.h"
#include "dialer.h"
#include "call_ui.h"
#include "call_log.h"

struct _LiquidPhoneWindow {
    GtkApplicationWindow parent;
    GtkWidget *stack;
    GtkWidget *dialer;
    GtkWidget *call_ui;
    GtkWidget *call_log;
    GtkWidget *header_bar;
    GtkWidget *view_switcher;
};

G_DEFINE_TYPE(LiquidPhoneWindow, liquid_phone_window, GTK_TYPE_APPLICATION_WINDOW)

static void liquid_phone_window_init(LiquidPhoneWindow *self) {
    gtk_widget_set_size_request(GTK_WIDGET(self), 360, 720);
    gtk_window_set_default_size(GTK_WINDOW(self), 360, 720);
    gtk_window_set_resizable(GTK_WINDOW(self), FALSE);
    gtk_window_set_decorated(GTK_WINDOW(self), FALSE);

    self->stack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(self->stack), GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT_RIGHT);
    gtk_stack_set_transition_duration(GTK_STACK(self->stack), 300);
    gtk_window_set_child(GTK_WINDOW(self), self->stack);

    self->dialer = liquid_dialer_new(self);
    self->call_ui = liquid_call_ui_new(self);
    self->call_log = liquid_call_log_new(self);

    gtk_stack_add_named(GTK_STACK(self->stack), self->dialer, "dialer");
    gtk_stack_add_named(GTK_STACK(self->stack), self->call_ui, "call");
    gtk_stack_add_named(GTK_STACK(self->stack), self->call_log, "log");

    self->header_bar = adw_header_bar_new();
    gtk_widget_add_css_class(self->header_bar, "flat");

    self->view_switcher = adw_view_switcher_new();
    adw_view_switcher_set_stack(ADW_VIEW_SWITCHER(self->view_switcher), GTK_STACK(self->stack));
    adw_view_switcher_set_policy(ADW_VIEW_SWITCHER(self->view_switcher), ADW_VIEW_SWITCHER_POLICY_WIDE);
    adw_header_bar_set_title_widget(ADW_HEADER_BAR(self->header_bar), self->view_switcher);

    GtkWidget *toolbar = adw_toolbar_view_new();
    adw_toolbar_view_set_top_bars(ADW_TOOLBAR_VIEW(toolbar), gtk_widget_get_first_child(GTK_WIDGET(self->header_bar)) ? GTK_WIDGET(self->header_bar) : NULL);
    adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(toolbar), self->stack);
    gtk_window_set_child(GTK_WINDOW(self), toolbar);

    gtk_stack_set_visible_child_name(GTK_STACK(self->stack), "dialer");
}

static void liquid_phone_window_class_init(LiquidPhoneWindowClass *klass) {
}

GtkWindow *liquid_phone_window_new(LiquidPhoneApplication *app) {
    return g_object_new(LIQUID_PHONE_WINDOW_TYPE, "application", app, NULL);
}

void liquid_phone_window_show_dialer(LiquidPhoneWindow *self) {
    gtk_stack_set_visible_child_name(GTK_STACK(self->stack), "dialer");
}

void liquid_phone_window_show_call(LiquidPhoneWindow *self) {
    gtk_stack_set_visible_child_name(GTK_STACK(self->stack), "call");
}

void liquid_phone_window_show_log(LiquidPhoneWindow *self) {
    gtk_stack_set_visible_child_name(GTK_STACK(self->stack), "log");
}