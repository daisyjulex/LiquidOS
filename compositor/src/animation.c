#include <math.h>
#include <stdlib.h>
#include "animation.h"

#define SPRING_STIFFNESS 180.0f
#define SPRING_DAMPING 14.0f
#define EPSILON 0.001f

void liquid_animation_init(struct liquid_animation_state *state) {
    state->animations = NULL;
    state->count = 0;
    state->capacity = 0;
    state->last_time = 0;
}

void liquid_animation_finish(struct liquid_animation_state *state) {
    for (size_t i = 0; i < state->count; i++) {
        free(state->animations[i].user_data);
    }
    free(state->animations);
    state->animations = NULL;
    state->count = 0;
    state->capacity = 0;
}

static float spring_step(float x, float v, float target, float dt) {
    float displacement = x - target;
    float spring_force = -SPRING_STIFFNESS * displacement;
    float damping_force = -SPRING_DAMPING * v;
    float acceleration = spring_force + damping_force;
    float new_v = v + acceleration * dt;
    float new_x = x + new_v * dt;
    return new_x;
}

static float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

static float ease_out_cubic(float t) {
    return 1 - powf(1 - t, 3);
}

static float ease_in_out_cubic(float t) {
    return t < 0.5 ? 4 * t * t * t : 1 - powf(-2 * t + 2, 3) / 2;
}

struct liquid_animation *liquid_animation_create(
    struct liquid_animation_state *state,
    enum liquid_animation_type type,
    float *target,
    float end_value,
    float duration,
    enum liquid_easing easing,
    void (*callback)(void *),
    void *user_data
) {
    if (state->count >= state->capacity) {
        size_t new_cap = state->capacity ? state->capacity * 2 : 16;
        struct liquid_animation *new_arr = realloc(state->animations, new_cap * sizeof(*new_arr));
        if (!new_arr) return NULL;
        state->animations = new_arr;
        state->capacity = new_cap;
    }

    struct liquid_animation *anim = &state->animations[state->count++];
    anim->type = type;
    anim->target = target;
    anim->start_value = *target;
    anim->end_value = end_value;
    anim->duration = duration;
    anim->elapsed = 0;
    anim->easing = easing;
    anim->callback = callback;
    anim->user_data = user_data;
    anim->completed = false;
    anim->spring_velocity = 0;

    return anim;
}

void liquid_animation_destroy(struct liquid_animation_state *state, struct liquid_animation *anim) {
    for (size_t i = 0; i < state->count; i++) {
        if (&state->animations[i] == anim) {
            free(anim->user_data);
            state->animations[i] = state->animations[--state->count];
            return;
        }
    }
}

void liquid_animation_update(struct liquid_animation_state *state, float dt) {
    for (size_t i = 0; i < state->count; ) {
        struct liquid_animation *anim = &state->animations[i];
        anim->elapsed += dt;

        float progress = anim->elapsed / anim->duration;
        float t = progress;

        if (anim->type == LIQUID_ANIM_SPRING) {
            *anim->target = spring_step(*anim->target, anim->spring_velocity, anim->end_value, dt);
            anim->spring_velocity = (*anim->target - anim->start_value) / dt;
            if (fabsf(*anim->target - anim->end_value) < EPSILON && fabsf(anim->spring_velocity) < EPSILON) {
                *anim->target = anim->end_value;
                anim->completed = true;
            }
        } else {
            if (progress >= 1.0f) {
                t = 1.0f;
                anim->completed = true;
            }

            switch (anim->easing) {
                case LIQUID_EASE_LINEAR: break;
                case LIQUID_EASE_OUT_CUBIC: t = ease_out_cubic(t); break;
                case LIQUID_EASE_IN_OUT_CUBIC: t = ease_in_out_cubic(t); break;
                case LIQUID_EASE_OUT_ELASTIC:
                    t = 1 - powf(2, -10 * t) * sinf((t * 10 - 0.75) * 2 * M_PI / 0.75);
                    break;
                case LIQUID_EASE_OUT_BOUNCE:
                    if (t < 1/2.75f) t = 7.5625f * t * t;
                    else if (t < 2/2.75f) t = 7.5625f * (t -= 1.5/2.75f) * t + 0.75f;
                    else if (t < 2.5/2.75f) t = 7.5625f * (t -= 2.25/2.75f) * t + 0.9375f;
                    else t = 7.5625f * (t -= 2.625/2.75f) * t + 0.984375f;
                    break;
            }

            *anim->target = lerp(anim->start_value, anim->end_value, t);
        }

        if (anim->completed) {
            if (anim->callback) anim->callback(anim->user_data);
            liquid_animation_destroy(state, anim);
        } else {
            i++;
        }
    }
}

struct liquid_animation *liquid_animate_float(
    struct liquid_animation_state *state,
    float *target,
    float end_value,
    float duration,
    enum liquid_easing easing
) {
    return liquid_animation_create(state, LIQUID_ANIM_EASE, target, end_value, duration, easing, NULL, NULL);
}

struct liquid_animation *liquid_spring_float(
    struct liquid_animation_state *state,
    float *target,
    float end_value
) {
    return liquid_animation_create(state, LIQUID_ANIM_SPRING, target, end_value, 0, LIQUID_EASE_LINEAR, NULL, NULL);
}

struct liquid_animation *liquid_morph_create(
    struct liquid_animation_state *state,
    float *vertices,
    const float *target_vertices,
    size_t count,
    float duration,
    enum liquid_easing easing
) {
    struct liquid_morph_data *data = calloc(1, sizeof(*data));
    data->vertices = vertices;
    data->target_vertices = target_vertices;
    data->count = count;
    data->start_vertices = malloc(count * sizeof(float));
    memcpy(data->start_vertices, vertices, count * sizeof(float));

    return liquid_animation_create(state, LIQUID_ANIM_MORPH, NULL, 0, duration, easing,
        (void(*)(void*))liquid_morph_callback, data);
}

void liquid_morph_callback(void *user_data) {
    struct liquid_morph_data *data = user_data;
    free(data->start_vertices);
    free(data);
}