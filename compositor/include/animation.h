#pragma once

enum liquid_animation_type {
    LIQUID_ANIM_EASE,
    LIQUID_ANIM_SPRING,
    LIQUID_ANIM_MORPH,
};

enum liquid_easing {
    LIQUID_EASE_LINEAR,
    LIQUID_EASE_OUT_CUBIC,
    LIQUID_EASE_IN_OUT_CUBIC,
    LIQUID_EASE_OUT_ELASTIC,
    LIQUID_EASE_OUT_BOUNCE,
};

struct liquid_animation {
    enum liquid_animation_type type;
    float *target;
    float start_value;
    float end_value;
    float duration;
    float elapsed;
    enum liquid_easing easing;
    void (*callback)(void *);
    void *user_data;
    bool completed;
    float spring_velocity;
};

struct liquid_morph_data;

struct liquid_animation_state {
    struct liquid_animation *animations;
    size_t count;
    size_t capacity;
    uint64_t last_time;
};

void liquid_animation_init(struct liquid_animation_state *state);
void liquid_animation_finish(struct liquid_animation_state *state);
void liquid_animation_update(struct liquid_animation_state *state, float dt);

struct liquid_animation *liquid_animation_create(
    struct liquid_animation_state *state,
    enum liquid_animation_type type,
    float *target,
    float end_value,
    float duration,
    enum liquid_easing easing,
    void (*callback)(void *),
    void *user_data
);

void liquid_animation_destroy(struct liquid_animation_state *state, struct liquid_animation *anim);

struct liquid_animation *liquid_animate_float(
    struct liquid_animation_state *state,
    float *target,
    float end_value,
    float duration,
    enum liquid_easing easing
);

struct liquid_animation *liquid_spring_float(
    struct liquid_animation_state *state,
    float *target,
    float end_value
);

struct liquid_animation *liquid_morph_create(
    struct liquid_animation_state *state,
    float *vertices,
    const float *target_vertices,
    size_t count,
    float duration,
    enum liquid_easing easing
);

void liquid_morph_callback(void *user_data);