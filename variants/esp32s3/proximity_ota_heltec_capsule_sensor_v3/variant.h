#pragma once

#include "../heltec_capsule_sensor_v3/variant.h"

#undef HAS_SCREEN
#define HAS_SCREEN 0

#undef GPS_RX_PIN
#undef GPS_TX_PIN
#undef PIN_GPS_RESET
#undef GPS_RESET_MODE
#undef PIN_GPS_PPS
#undef PIN_GPS_EN
#undef GPS_EN_ACTIVE

#define PROXIMITY_OTA_ENABLED 1
#define PROXIMITY_OTA_FWSTORE_LABEL "fwstore"
