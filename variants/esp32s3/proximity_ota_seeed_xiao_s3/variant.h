#pragma once

#include "../seeed_xiao_s3/variant.h"

#undef USCREEN_SSD1306
#undef USE_SSD1306
#undef HAS_SCREEN
#define HAS_SCREEN 0

#undef GPS_L76K
#undef GPS_RX_PIN
#undef GPS_TX_PIN
#undef HAS_GPS
#undef GPS_THREAD_INTERVAL
#undef PIN_SERIAL1_RX
#undef PIN_SERIAL1_TX
#undef PIN_GPS_STANDBY

#define PROXIMITY_OTA_ENABLED 1
#define PROXIMITY_OTA_FWSTORE_LABEL "fwstore"
