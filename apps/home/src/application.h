#pragma once

#include <adwaita.h>

#define LIQUID_HOME_APP_ID "org.liquid.Home"

G_DECLARE_FINAL_TYPE(LiquidHomeApplication, liquid_home_application, LIQUID, HOME_APPLICATION, AdwApplication)

LiquidHomeApplication *liquid_home_application_new(void);