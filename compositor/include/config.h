#pragma once

struct liquid_config {
    bool animations_enabled;
    float animation_speed;
    bool particles_enabled;
    bool ripples_enabled;
    float particle_density;
    char *theme;
    float corner_radius;
    float blur_radius;
    bool reduce_motion;
};

void liquid_config_load(const char *path, struct liquid_config *config);
void liquid_config_defaults(struct liquid_config *config);
void liquid_config_free(struct liquid_config *config);