#pragma once

#include <adwaita.h>

#define LIQUID_CONTACTS_APP_ID "org.liquid.Contacts"

G_DECLARE_FINAL_TYPE(LiquidContactsApplication, liquid_contacts_application, LIQUID, CONTACTS_APPLICATION, AdwApplication)

LiquidContactsApplication *liquid_contacts_application_new(void);