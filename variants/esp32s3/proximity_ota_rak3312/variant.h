#pragma once

#include "../rak3312/variant.h"

#undef HAS_SCREEN
#define HAS_SCREEN 0

#undef HAS_GPS
#undef GPS_TX_PIN
#undef GPS_RX_PIN

#define PROXIMITY_OTA_ENABLED 1
#define PROXIMITY_OTA_FWSTORE_LABEL "fwstore"
