#pragma once

#include <adwaita.h>

#define LIQUID_SETTINGS_APP_ID "org.liquid.Settings"

G_DECLARE_FINAL_TYPE(LiquidSettingsApplication, liquid_settings_application, LIQUID, SETTINGS_APPLICATION, AdwApplication)

LiquidSettingsApplication *liquid_settings_application_new(void);