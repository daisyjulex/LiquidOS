#pragma once

#include <wlr/render/wlr_renderer.h>
#include <wlr/types/wlr_output.h>

struct liquid_particle {
    float x, y;
    float vx, vy;
    float life;
    float size;
    float hue;
    float scale;
    float alpha;
};

struct liquid_ripple {
    float x, y;
    float radius;
    float life;
    float hue;
    float alpha;
};

struct liquid_morph_data {
    float *vertices;
    const float *target_vertices;
    float *start_vertices;
    size_t count;
};

struct liquid_effects_state {
    struct wlr_renderer *renderer;
    struct liquid_particle *particles;
    int particle_count;
    struct liquid_ripple *ripples;
    int ripple_count;
    float time;
};

void liquid_effects_init(struct liquid_effects_state *state, struct wlr_renderer *renderer);
void liquid_effects_finish(struct liquid_effects_state *state);
void liquid_effects_update(struct liquid_effects_state *state, float dt);
void liquid_effects_render(struct liquid_effects_state *state, struct wlr_output *output, struct wlr_renderer *renderer);

void liquid_spawn_particles(struct liquid_effects_state *state, float x, float y, int count, float hue);
void liquid_spawn_ripple(struct liquid_effects_state *state, float x, float y, float hue);
void liquid_morph_path(float *vertices, const float *start, const float *end, size_t count, float t);

void hsv_to_rgba(float h, float s, float v, float a, float *rgba);