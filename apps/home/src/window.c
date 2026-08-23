#include "window.h"
#include "app_grid.h"
#include "quick_settings.h"

struct _LiquidHomeWindow {
    GtkApplicationWindow parent;
    GtkWidget *main_overlay;
    GtkWidget *app_grid;
    GtkWidget *quick_settings;
    GtkWidget *time_label;
    GtkWidget *date_label;
    guint clock_timeout;
};

G_DEFINE_TYPE(LiquidHomeWindow, liquid_home_window, GTK_TYPE_APPLICATION_WINDOW)

static void update_clock(LiquidHomeWindow *self) {
    GDateTime *now = g_date_time_new_now_local();
    char *time = g_date_time_format(now, "%H:%M");
    char *date = g_date_time_format(now, "%A, %d de %B");
    gtk_label_set_text(GTK_LABEL(self->time_label), time);
    gtk_label_set_text(GTK_LABEL(self->date_label), date);
    g_free(time);
    g_free(date);
    g_date_time_unref(now);
}

static gboolean clock_tick(gpointer user_data) {
    update_clock(LIQUID_HOME_WINDOW(user_data));
    return G_SOURCE_CONTINUE;
}

static void on_app_activated(LiquidAppGrid *grid, const char *app_id, LiquidHomeWindow *self) {
    g_app_info_launch_default_for_uri(app_id, NULL, NULL);
}

static void on_quick_settings_toggled(GtkGestureClick *gesture, int n_press, double x, double y, LiquidHomeWindow *self) {
    bool visible = gtk_widget_get_visible(self->quick_settings);
    gtk_widget_set_visible(self->quick_settings, !visible);
    if (!visible) {
        gtk_widget_add_css_class(self->quick_settings, "liquid-animate-in");
    }
}

static void liquid_home_window_init(LiquidHomeWindow *self) {
    gtk_widget_set_size_request(GTK_WIDGET(self), 360, 720);
    gtk_window_set_default_size(GTK_WINDOW(self), 360, 720);
    gtk_window_set_resizable(GTK_WINDOW(self), FALSE);
    gtk_window_set_decorated(GTK_WINDOW(self), FALSE);

    // Main overlay for layering
    self->main_overlay = gtk_overlay_new();
    gtk_window_set_child(GTK_WINDOW(self), self->main_overlay);

    // Background
    GtkWidget *bg = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_add_css_class(bg, "liquid-home-bg");
    gtk_overlay_set_child(GTK_OVERLAY(self->main_overlay), bg);

    // App Grid
    self->app_grid = liquid_app_grid_new();
    g_signal_connect(self->app_grid, "app-activated", G_CALLBACK(on_app_activated), self);
    gtk_overlay_add_overlay(GTK_OVERLAY(self->main_overlay), self->app_grid);

    // Top bar with time
    GtkWidget *top_bar = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_margin_top(top_bar, 48);
    gtk_widget_set_margin_start(top_bar, 24);
    gtk_widget_set_margin_end(top_bar, 24);
    gtk_widget_add_css_class(top_bar, "liquid-home-topbar");
    
    self->time_label = gtk_label_new("");
    gtk_widget_add_css_class(self->time_label, "liquid-home-time");
    gtk_widget_set_halign(self->time_label, GTK_ALIGN_START);
    
    self->date_label = gtk_label_new("");
    gtk_widget_add_css_class(self->date_label, "liquid-home-date");
    gtk_widget_set_halign(self->date_label, GTK_ALIGN_START);
    
    gtk_box_append(GTK_BOX(top_bar), self->time_label);
    gtk_box_append(GTK_BOX(top_bar), self->date_label);
    gtk_overlay_add_overlay(GTK_OVERLAY(self->main_overlay), top_bar);

    // Quick Settings (swipe down from top)
    self->quick_settings = liquid_quick_settings_new();
    gtk_widget_set_visible(self->quick_settings, FALSE);
    gtk_widget_set_valign(self->quick_settings, GTK_ALIGN_START);
    gtk_widget_set_vexpand(self->quick_settings, FALSE);
    gtk_overlay_add_overlay(GTK_OVERLAY(self->main_overlay), self->quick_settings);

    // Swipe gesture for quick settings
    GtkGesture *swipe = gtk_gesture_swipe_new(GTK_WIDGET(self));
    gtk_gesture_single_set_button(GTK_GESTURE_SINGLE(swipe), 0);
    g_signal_connect(swipe, "swipe", G_CALLBACK(+[](GtkGestureSwipe *g, double vx, double vy, LiquidHomeWindow *self) {
        if (vy > 0 && vx == 0) { // Down swipe
            gtk_widget_set_visible(self->quick_settings, TRUE);
            gtk_widget_add_css_class(self->quick_settings, "liquid-animate-in");
        } else if (vy < 0) { // Up swipe
            gtk_widget_set_visible(self->quick_settings, FALSE);
        }
    }), self);
    gtk_widget_add_controller(GTK_WIDGET(self), GTK_EVENT_CONTROLLER(swipe));

    // Clock
    update_clock(self);
    self->clock_timeout = g_timeout_add_seconds(30, clock_tick, self);
}

static void liquid_home_window_dispose(GObject *object) {
    LiquidHomeWindow *self = LIQUID_HOME_WINDOW(object);
    if (self->clock_timeout) {
        g_source_remove(self->clock_timeout);
        self->clock_timeout = 0;
    }
    G_OBJECT_CLASS(liquid_home_window_parent_class)->dispose(object);
}

static void liquid_home_window_class_init(LiquidHomeWindowClass *klass) {
    G_OBJECT_CLASS(klass)->dispose = liquid_home_window_dispose;
    gtk_widget_class_set_css_name(GTK_WIDGET_CLASS(klass), "liquid-home-window");
}

GtkWindow *liquid_home_window_new(LiquidHomeApplication *app) {
    return g_object_new(LIQUID_HOME_WINDOW_TYPE, "application", app, NULL);
}