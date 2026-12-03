#pragma once

#include "../heltec_wireless_tracker_v2/variant.h"

#undef HAS_SCREEN
#define HAS_SCREEN 0

#undef HAS_SPI_TFT
#undef ST7735S
#undef USE_TFTDISPLAY
#undef SCREEN_ROTATE
#undef TFT_HEIGHT
#undef TFT_WIDTH
#undef DISPLAY_FORCE_SMALL_FONTS

#undef GPS_RX_PIN
#undef GPS_TX_PIN
#undef PIN_GPS_RESET
#undef PIN_GPS_PPS
#undef GPS_RESET_MODE
#undef GPS_UC6580
#undef GPS_BAUDRATE

#define PROXIMITY_OTA_ENABLED 1
#define PROXIMITY_OTA_FWSTORE_LABEL "fwstore"
