#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <wayland-server-core.h>
#include <wlr/backend.h>
#include <wlr/render/allocator.h>
#include <wlr/render/wlr_renderer.h>
#include <wlr/types/wlr_compositor.h>
#include <wlr/types/wlr_data_device.h>
#include <wlr/types/wlr_output.h>
#include <wlr/types/wlr_output_layout.h>
#include <wlr/types/wlr_scene.h>
#include <wlr/types/wlr_seat.h>
#include <wlr/types/wlr_xdg_shell.h>
#include <wlr/types/wlr_layer_shell_v1.h>
#include <wlr/types/wlr_input_method_v2.h>
#include <wlr/types/wlr_text_input_v3.h>
#include <wlr/util/log.h>
#include "compositor.h"
#include "config.h"
#include "animation.h"
#include "liquid_effects.h"

struct liquid_server server = {0};

static void handle_signal(int signo) {
    wl_display_terminate(server.wl_display);
}

static void load_config(const char *path) {
    liquid_config_load(path, &server.config);
}

int main(int argc, char *argv[]) {
    const char *config_path = "/etc/liquid/liquid.ini";
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-c") == 0 && i + 1 < argc) {
            config_path = argv[++i];
        }
    }

    wlr_log_init(WLR_INFO, NULL);
    wlr_log(WLR_INFO, "Starting Liquid Compositor v0.1.0");

    server.wl_display = wl_display_create();
    if (!server.wl_display) {
        wlr_log(WLR_ERROR, "Failed to create Wayland display");
        return 1;
    }

    const char *socket = wl_display_add_socket_auto(server.wl_display);
    if (!socket) {
        wlr_log(WLR_ERROR, "Failed to add socket");
        return 1;
    }
    setenv("WAYLAND_DISPLAY", socket, true);

    load_config(config_path);

    server.backend = wlr_backend_autocreate(server.wl_display, NULL);
    if (!server.backend) {
        wlr_log(WLR_ERROR, "Failed to create backend");
        return 1;
    }

    server.renderer = wlr_renderer_autocreate(server.backend);
    if (!server.renderer) {
        wlr_log(WLR_ERROR, "Failed to create renderer");
        return 1;
    }
    wlr_renderer_init_wl_display(server.renderer, server.wl_display);

    server.allocator = wlr_allocator_autocreate(server.backend, server.renderer);
    if (!server.allocator) {
        wlr_log(WLR_ERROR, "Failed to create allocator");
        return 1;
    }

    server.scene = wlr_scene_create();
    if (!server.scene) {
        wlr_log(WLR_ERROR, "Failed to create scene");
        return 1;
    }

    server.compositor = wlr_compositor_create(server.wl_display, 5, server.renderer);
    wlr_data_device_manager_create(server.wl_display);

    server.output_layout = wlr_output_layout_create(server.wl_display);
    server.scene_output_layout = wlr_scene_attach_output_layout(server.scene, server.output_layout);

    liquid_animation_init(&server.animation);
    liquid_effects_init(&server.effects, server.renderer);

    compositor_setup(&server);
    input_setup(&server);
    xdg_shell_setup(&server);
    layer_shell_setup(&server);
    ipc_setup(&server);

    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    if (!wlr_backend_start(server.backend)) {
        wlr_log(WLR_ERROR, "Failed to start backend");
        return 1;
    }

    wlr_log(WLR_INFO, "Liquid Compositor running on %s", socket);
    wl_display_run(server.wl_display);

    liquid_effects_finish(&server.effects);
    liquid_animation_finish(&server.animation);
    wlr_scene_node_destroy(&server.scene->tree.node);
    wl_display_destroy(server.wl_display);
    return 0;
}