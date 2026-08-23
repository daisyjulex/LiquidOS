#pragma once

#include <adwaita.h>

#define LIQUID_PHONE_APP_ID "org.liquid.Phone"

G_DECLARE_FINAL_TYPE(LiquidPhoneApplication, liquid_phone_application, LIQUID, PHONE_APPLICATION, AdwApplication)

LiquidPhoneApplication *liquid_phone_application_new(void);