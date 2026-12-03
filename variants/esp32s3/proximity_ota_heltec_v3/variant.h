#pragma once

#include "../heltec_v3/variant.h"

#undef USE_SSD1306
#undef RESET_OLED
#undef I2C_SDA1
#undef I2C_SCL1
#undef HAS_SCREEN
#define HAS_SCREEN 0

#define PROXIMITY_OTA_ENABLED 1
#define PROXIMITY_OTA_FWSTORE_LABEL "fwstore"
