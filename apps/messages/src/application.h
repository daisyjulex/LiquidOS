#pragma once

#include <adwaita.h>

#define LIQUID_MESSAGES_APP_ID "org.liquid.Messages"

G_DECLARE_FINAL_TYPE(LiquidMessagesApplication, liquid_messages_application, LIQUID, MESSAGES_APPLICATION, AdwApplication)

LiquidMessagesApplication *liquid_messages_application_new(void);