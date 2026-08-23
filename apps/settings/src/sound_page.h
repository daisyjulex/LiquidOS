#pragma once

#include <gtk/gtk.h>

G_DECLARE_FINAL_TYPE(LiquidSoundPage, liquid_sound_page, LIQUID, SOUND_PAGE, GtkWidget)

GtkWidget *liquid_sound_page_new(void);