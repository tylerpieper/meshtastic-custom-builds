#pragma once

#include "../heltec_v4_r8/variant.h"

#undef HAS_SCREEN
#define HAS_SCREEN 0

#undef HAS_TRAFFIC_MANAGEMENT
#define HAS_TRAFFIC_MANAGEMENT 0

#undef GPS_L76K
#undef PIN_GPS_RESET
#undef PIN_GPS_EN
#undef GPS_EN_ACTIVE
#undef PERIPHERAL_WARMUP_MS
#undef PIN_GPS_PPS
#undef GPS_TX_PIN
#undef GPS_RX_PIN
#undef GPS_THREAD_INTERVAL

#define LED_POWER 46
#define PROXIMITY_OTA_ENABLED 1
#define PROXIMITY_OTA_FWSTORE_LABEL "fwstore"
