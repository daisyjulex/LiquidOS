#pragma once

#include <wayland-server-core.h>
#include <wlr/backend.h>
#include <wlr/render/wlr_renderer.h>
#include <wlr/render/allocator.h>
#include <wlr/types/wlr_compositor.h>
#include <wlr/types/wlr_output.h>
#include <wlr/types/wlr_output_layout.h>
#include <wlr/types/wlr_scene.h>
#include <wlr/types/wlr_seat.h>
#include <wlr/types/wlr_xdg_shell.h>
#include <wlr/types/wlr_layer_shell_v1.h>
#include <wlr/types/wlr_input_method_v2.h>
#include <wlr/types/wlr_text_input_v3.h>

#include "animation.h"
#include "liquid_effects.h"
#include "config.h"

struct liquid_view;
struct liquid_output;
struct liquid_keyboard;
struct liquid_pointer;
struct liquid_touch;

struct liquid_server {
    struct wl_display *wl_display;
    struct wlr_backend *backend;
    struct wlr_renderer *renderer;
    struct wlr_allocator *allocator;
    struct wlr_scene *scene;
    struct wlr_scene_output_layout *scene_output_layout;
    struct wlr_compositor *compositor;
    struct wlr_output_layout *output_layout;
    struct wlr_seat *seat;
    struct wlr_xdg_shell *xdg_shell;
    struct wlr_layer_shell_v1 *layer_shell;
    struct wlr_input_method_manager_v2 *input_method;
    struct wlr_text_input_manager_v3 *text_input;

    struct liquid_config config;
    struct liquid_animation_state animation;
    struct liquid_effects_state effects;

    struct wl_list views;
    struct wl_list outputs;
    struct wl_list keyboards;
    struct wl_list pointers;
    struct wl_list touches;

    struct liquid_view *focused_view;
    struct liquid_view *grabbed_view;
    double grab_x, grab_y;

    struct wl_event_source *idle_source;
    bool shutting_down;
};

struct liquid_view {
    struct wlr_scene_tree *scene_tree;
    struct wlr_xdg_toplevel *xdg_toplevel;
    struct wlr_xdg_surface *xdg_surface;
    struct wl_list link;
    struct wl_listener map;
    struct wl_listener unmap;
    struct wl_listener destroy;
    struct wl_listener commit;
    struct wl_listener request_move;
    struct wl_listener request_resize;
    struct wl_listener request_maximize;
    struct wl_listener request_fullscreen;
    struct wl_listener set_title;
    struct wl_listener set_app_id;
    struct liquid_animation anim;
    bool mapped;
    bool fullscreen;
    bool maximized;
    char *title;
    char *app_id;
};

struct liquid_output {
    struct wlr_output *wlr_output;
    struct wl_list link;
    struct wl_listener frame;
    struct wl_listener destroy;
    struct wl_listener request_state;
    struct liquid_scene_output *scene_output;
    struct liquid_animation wallpaper_anim;
};

void compositor_setup(struct liquid_server *server);
void compositor_new_output(struct wlr_output *output);
void compositor_output_remove(struct liquid_output *output);
struct liquid_view *compositor_view_at(double lx, double ly, struct wlr_surface **surface, double *sx, double *sy);
void compositor_focus_view(struct liquid_view *view);
void compositor_begin_interactive(struct liquid_view *view, enum liquid_cursor_mode mode, uint32_t edges);
void compositor_process_input(struct liquid_server *server, uint32_t time_msec);