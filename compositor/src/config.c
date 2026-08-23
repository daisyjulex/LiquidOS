#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"

void liquid_config_defaults(struct liquid_config *config) {
    config->animations_enabled = true;
    config->animation_speed = 1.0f;
    config->particles_enabled = true;
    config->ripples_enabled = true;
    config->particle_density = 1.0f;
    config->theme = strdup("liquid-blue");
    config->corner_radius = 16.0f;
    config->blur_radius = 20.0f;
    config->reduce_motion = false;
}

void liquid_config_load(const char *path, struct liquid_config *config) {
    liquid_config_defaults(config);
    
    FILE *f = fopen(path, "r");
    if (!f) return;

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        char *key = strtok(line, "=");
        char *val = strtok(NULL, "\n");
        if (!key || !val) continue;

        if (strcmp(key, "animations_enabled") == 0) config->animations_enabled = atoi(val);
        else if (strcmp(key, "animation_speed") == 0) config->animation_speed = atof(val);
        else if (strcmp(key, "particles_enabled") == 0) config->particles_enabled = atoi(val);
        else if (strcmp(key, "ripples_enabled") == 0) config->ripples_enabled = atoi(val);
        else if (strcmp(key, "particle_density") == 0) config->particle_density = atof(val);
        else if (strcmp(key, "theme") == 0) {
            free(config->theme);
            config->theme = strdup(val);
        } else if (strcmp(key, "corner_radius") == 0) config->corner_radius = atof(val);
        else if (strcmp(key, "blur_radius") == 0) config->blur_radius = atof(val);
        else if (strcmp(key, "reduce_motion") == 0) config->reduce_motion = atoi(val);
    }
    fclose(f);
}

void liquid_config_free(struct liquid_config *config) {
    free(config->theme);
}