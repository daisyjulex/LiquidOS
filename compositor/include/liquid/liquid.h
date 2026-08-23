#pragma once

#include <glib.h>

#define LIQUID_VERSION "0.1.0"

typedef enum {
    LIQUID_THEME_BLUE,
    LIQUID_THEME_GREEN,
    LIQUID_THEME_PURPLE,
    LIQUID_THEME_AMBER,
    LIQUID_THEME_TEAL,
} LiquidTheme;

typedef struct _LiquidStyle LiquidStyle;

LiquidStyle *liquid_style_new(LiquidTheme theme);
void liquid_style_free(LiquidStyle *style);

float liquid_style_get_corner_radius(LiquidStyle *style);
float liquid_style_get_blur_radius(LiquidStyle *style);
void liquid_style_get_color(LiquidStyle *style, const char *name, float *r, float *g, float *b, float *a);
const char *liquid_style_get_font(LiquidStyle *style, const char *role);

typedef struct _LiquidAnimation LiquidAnimation;

LiquidAnimation *liquid_animation_new(float duration);
void liquid_animation_free(LiquidAnimation *anim);
void liquid_animation_set_easing(LiquidAnimation *anim, int easing);
void liquid_animation_set_spring(LiquidAnimation *anim, float stiffness, float damping);
void liquid_animation_add_target(LiquidAnimation *anim, float *target, float end);
void liquid_animation_start(LiquidAnimation *anim);
bool liquid_animation_update(LiquidAnimation *anim, float dt);
bool liquid_animation_is_finished(LiquidAnimation *anim);

typedef enum {
    LIQUID_EASE_LINEAR = 0,
    LIQUID_EASE_OUT_CUBIC,
    LIQUID_EASE_IN_OUT_CUBIC,
    LIQUID_EASE_OUT_ELASTIC,
    LIQUID_EASE_OUT_BOUNCE,
    LIQUID_EASE_SPRING,
} LiquidEasing;

void liquid_morph_path(float *vertices, const float *start, const float *end, size_t count, float t);
void liquid_particle_burst(float x, float y, int count, float hue);
void liquid_ripple_spawn(float x, float y, float hue);