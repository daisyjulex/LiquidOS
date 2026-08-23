#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "liquid_effects.h"

#define MAX_PARTICLES 512
#define MAX_RIPPLES 32
#define PARTICLE_LIFETIME 1.5f
#define RIPPLE_LIFETIME 0.8f

void liquid_effects_init(struct liquid_effects_state *state, struct wlr_renderer *renderer) {
    state->renderer = renderer;
    state->particles = calloc(MAX_PARTICLES, sizeof(struct liquid_particle));
    state->particle_count = 0;
    state->ripples = calloc(MAX_RIPPLES, sizeof(struct liquid_ripple));
    state->ripple_count = 0;
    state->time = 0;
    srand(time(NULL));
}

void liquid_effects_finish(struct liquid_effects_state *state) {
    free(state->particles);
    free(state->ripples);
}

void liquid_effects_update(struct liquid_effects_state *state, float dt) {
    state->time += dt;

    for (int i = 0; i < state->particle_count; ) {
        struct liquid_particle *p = &state->particles[i];
        p->life -= dt;
        p->x += p->vx * dt;
        p->y += p->vy * dt;
        p->vx *= 0.98f;
        p->vy *= 0.98f;
        p->vy += 50.0f * dt;
        p->scale = p->life / PARTICLE_LIFETIME;
        p->alpha = p->life / PARTICLE_LIFETIME;

        if (p->life <= 0) {
            state->particles[i] = state->particles[--state->particle_count];
        } else {
            i++;
        }
    }

    for (int i = 0; i < state->ripple_count; ) {
        struct liquid_ripple *r = &state->ripples[i];
        r->life -= dt;
        r->radius += 300.0f * dt;
        r->alpha = (r->life / RIPPLE_LIFETIME) * 0.4f;

        if (r->life <= 0) {
            state->ripples[i] = state->ripples[--state->ripple_count];
        } else {
            i++;
        }
    }
}

void liquid_spawn_particles(struct liquid_effects_state *state, float x, float y, int count, float hue) {
    for (int i = 0; i < count && state->particle_count < MAX_PARTICLES; i++) {
        struct liquid_particle *p = &state->particles[state->particle_count++];
        float angle = (float)rand() / RAND_MAX * 2 * M_PI;
        float speed = 50.0f + (float)rand() / RAND_MAX * 100.0f;
        p->x = x;
        p->y = y;
        p->vx = cosf(angle) * speed;
        p->vy = sinf(angle) * speed - 50.0f;
        p->life = PARTICLE_LIFETIME * (0.5f + (float)rand() / RAND_MAX * 0.5f);
        p->size = 3.0f + (float)rand() / RAND_MAX * 5.0f;
        p->hue = hue;
        p->scale = 1.0f;
        p->alpha = 1.0f;
    }
}

void liquid_spawn_ripple(struct liquid_effects_state *state, float x, float y, float hue) {
    if (state->ripple_count >= MAX_RIPPLES) return;
    struct liquid_ripple *r = &state->ripples[state->ripple_count++];
    r->x = x;
    r->y = y;
    r->radius = 0;
    r->life = RIPPLE_LIFETIME;
    r->hue = hue;
    r->alpha = 0.4f;
}

void liquid_effects_render(struct liquid_effects_state *state, struct wlr_output *output, struct wlr_renderer *renderer) {
    struct wlr_box box = {0, 0, output->width, output->height};
    float matrix[9];
    wlr_matrix_project_box(matrix, &box, WL_OUTPUT_TRANSFORM_NORMAL, 0, output->transform_matrix);

    for (int i = 0; i < state->ripple_count; i++) {
        struct liquid_ripple *r = &state->ripples[i];
        float vertices[] = {
            r->x - r->radius, r->y - r->radius,
            r->x + r->radius, r->y - r->radius,
            r->x - r->radius, r->y + r->radius,
            r->x + r->radius, r->y + r->radius,
        };
        float color[4];
        hsv_to_rgba(r->hue, 0.6f, 1.0f, r->alpha, color);
        wlr_render_texture_with_matrix(renderer, NULL, matrix, color);
    }

    for (int i = 0; i < state->particle_count; i++) {
        struct liquid_particle *p = &state->particles[i];
        float vertices[] = {
            p->x - p->size * p->scale, p->y - p->size * p->scale,
            p->x + p->size * p->scale, p->y - p->size * p->scale,
            p->x - p->size * p->scale, p->y + p->size * p->scale,
            p->x + p->size * p->scale, p->y + p->size * p->scale,
        };
        float color[4];
        hsv_to_rgba(p->hue, 0.8f, 1.0f, p->alpha, color);
        wlr_render_texture_with_matrix(renderer, NULL, matrix, color);
    }
}

void hsv_to_rgba(float h, float s, float v, float a, float *rgba) {
    float c = v * s;
    float x = c * (1 - fabsf(fmodf(h / 60.0f, 2) - 1));
    float m = v - c;
    float r, g, b;

    if (h < 60) { r = c; g = x; b = 0; }
    else if (h < 120) { r = x; g = c; b = 0; }
    else if (h < 180) { r = 0; g = c; b = x; }
    else if (h < 240) { r = 0; g = x; b = c; }
    else if (h < 300) { r = x; g = 0; b = c; }
    else { r = c; g = 0; b = x; }

    rgba[0] = r + m;
    rgba[1] = g + m;
    rgba[2] = b + m;
    rgba[3] = a;
}

void liquid_morph_path(float *vertices, const float *start, const float *end, size_t count, float t) {
    for (size_t i = 0; i < count; i++) {
        vertices[i] = start[i] + (end[i] - start[i]) * t;
    }
}