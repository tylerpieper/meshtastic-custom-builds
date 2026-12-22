# PR Build: pr-12680 - Multi MQTT

> **Target Release:** `alpha-v2.8.3.65961e2`  
> **Generated:** `2026-12-22 06:29:10 UTC`  
> **Profile Summary:** Allow MQTT uplinks to uplink multiple copies of packets (with default-broker guard)  

---

## Upstream Pull Request Details

### [PR #12680: feat(mqtt): add USERPREFS_MQTT_UPLINK_ALL_SEEN with default-broker guard](https://github.com/meshtastic/firmware/pull/12680)
* **Author:** [@tylerpieper](https://github.com/tylerpieper)
* **PR Link:** https://github.com/meshtastic/firmware/pull/12680

#### Description

Supersedes #10531 (credit to @ianmcorvidae for the original implementation and design).

This PR re-architects `USERPREFS_MQTT_UPLINK_ALL_SEEN` onto current `develop` so private/analytics MQTT gateways can uplink duplicate copies and overheard rebroadcasts of their own decodable channel packets (preserving per-copy `relay_node`, `rx_snr`, `rx_rssi`, `hop_limit`, and `rx_time`).

### Summary of Changes

- **Opt-in compile-time flag (`USERPREFS_MQTT_UPLINK_ALL_SEEN`, default `0`):**
  - Added `USERPREFS_MQTT_UPLINK_ALL_SEEN` to `src/configuration.h` and a commented example in `userPrefs.jsonc`.
  - Compiled out completely when `0` outside `PIO_UNIT_TESTING`, adding zero flash/runtime overhead to default shipping builds.
- **Public default broker guard (`src/mqtt/MQTT.cpp`):**
  - Blocks duplicate/own-echo uplinks whenever `mqtt->isUsingDefaultServer()` is true and logs a warning at `MQTT` startup if `USERPREFS_MQTT_UPLINK_ALL_SEEN` is enabled with the default broker.
  - Hardened `isDefaultServer()` to trim leading/trailing ASCII whitespace and trailing DNS root dots (`.`), handle `parseHostAndPort()` NUL-termination at `:`, and compare case-insensitively without heap allocations.
- **Centralized `Router` integration (`src/mesh/Router.h`, `src/mesh/Router.cpp`):**
  - Extracted `Router::publishDecodedToMqtt()` for both `dispatchReceived()` and filtered copies (preserving upstream traceroute re-encryption and original-ciphertext fallback, while skipping publish if `mqtt.encryption_enabled` is true and no encrypted copy exists).
  - Added `Router::publishFilteredToMqtt()` called from `Router::perhapsHandleReceived()` for both `shouldFilterReceived(p)` duplicates/own-echoes and `isFromUs(p)` aged-out echoes before `clearRoutingAuthCache()`. `FloodingRouter.cpp`, `NextHopRouter.cpp`, and `perhapsUplinkOpaquePki()` remain untouched.
  - Excludes PKI DMs (both addressed to us and opaque), `via_mqtt` copies, and packets rejected by post-decode policy (`isFilteredByPostDecodePolicy()` matching `dispatchReceived()`'s pre-hop, NeighborInfo, Beacon, `CORE_PORTNUMS_ONLY`/`USERPREFS_EVENT_MODE`, and `USERPREFS_BLOCK_POSITION_ON_EVENT_CHANNEL` filters).
  - Recovers the wire ciphertext from `routingAuthCache` when `reprocessPacket()` decodes `p` in place on upgraded/repeated copies.
- **Unit Tests (`test/test_mqtt_uplink_all_seen/test_main.cpp`, `test/test_mqtt/MQTT.cpp`, `test/state-manifest.tsv`):**
  - Added 12 native unit tests covering default-off behavior, custom-broker duplicate uplinks with per-copy link metrics, normalized default-broker blocking, overheard own-packet rebroadcasts (in `PacketHistory` and aged out), PKI DM exclusion, `via_mqtt` exclusion, post-decode filter enforcement, upgraded duplicate in-place decode, plaintext MQTT mode, and `pktpool(live)` leak checking, plus `test_usingDefaultServerNormalized`.

### Verification

- Native `coverage` suite (ASan/LSan): `./bin/run-tests.sh` -> `GREEN 120/120 suites passed, all CLEAN` (including `test_mqtt_uplink_all_seen`, `test_mqtt`, `test_own_number_ingress`, and `test_packet_signing`).
- Formatting & lint: `trunk fmt` and `trunk check` passed with no issues on all 8 modified/added files.
- Embedded builds: verified `rak4631` with `-DUSERPREFS_MQTT_UPLINK_ALL_SEEN=1` (and `heltec-v3` flag `0`/`1` and `rak4631` `-DMESHTASTIC_EXCLUDE_MQTT=1` prior to the `strlen()` one-line adjustment in `MQTT.cpp`).
- Hardware testing on physical devices has not been run yet.

## 🤝 Attestations

- [x] I have tested that my proposed changes behave as described.
- [ ] I have tested that my proposed changes do not cause any obvious regressions on the following devices:
  - [ ] Heltec (Lora32) V3
  - [ ] LilyGo T-Deck
  - [ ] LilyGo T-Beam
  - [ ] RAK WisBlock 4631
  - [ ] Seeed Studio T-1000E tracker card
  - [ ] Other (please specify below)


<!-- This is an auto-generated comment: release notes by coderabbit.ai -->
<!-- coderabbit-ai-generated:v1 -->

## Summary by CodeRabbit

* **New Features**
  * Added an opt-in setting to send every seen, decodable channel-packet copy to MQTT, including duplicates and overheard rebroadcasts. It is off by default and does not enable these uplinks to the default public broker.
* **Bug Fixes**
  * Improved default MQTT broker recognition for hostnames with surrounding whitespace, different capitalization, trailing dots, or explicit ports.
  * Ensured queued messages restricted from the default broker remain filtered if the broker changes before they are sent.
<!-- end of auto-generated comment: release notes by coderabbit.ai -->

---

## Included Board Variants

| Variant | Files Available |
| :--- | :--- |
| [`axiometa-genesis-mini/`](axiometa-genesis-mini/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-axiometa-genesis-mini-2.8.3.65961e2.bin`, `firmware-axiometa-genesis-mini-2.8.3.65961e2.factory.bin`, `littlefs-axiometa-genesis-mini-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`chatter2/`](chatter2/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-chatter2-2.8.3.65961e2.bin`, `firmware-chatter2-2.8.3.65961e2.factory.bin`, `littlefs-chatter2-2.8.3.65961e2.bin`, `mt-esp32-ota.bin` |
| [`heltec-v3/`](heltec-v3/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-heltec-v3-2.8.3.65961e2.bin`, `firmware-heltec-v3-2.8.3.65961e2.factory.bin`, `littlefs-heltec-v3-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`heltec-v4/`](heltec-v4/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-heltec-v4-2.8.3.65961e2.bin`, `firmware-heltec-v4-2.8.3.65961e2.factory.bin`, `littlefs-heltec-v4-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`heltec-v4-tft/`](heltec-v4-tft/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-heltec-v4-tft-2.8.3.65961e2.bin`, `firmware-heltec-v4-tft-2.8.3.65961e2.factory.bin`, `littlefs-heltec-v4-tft-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`heltec-v4r8/`](heltec-v4r8/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-heltec-v4-r8-oled-2.8.3.65961e2.bin`, `firmware-heltec-v4-r8-oled-2.8.3.65961e2.factory.bin`, `littlefs-heltec-v4-r8-oled-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`heltec-v4r8-tft/`](heltec-v4r8-tft/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-heltec-v4-r8-tft-2.8.3.65961e2.bin`, `firmware-heltec-v4-r8-tft-2.8.3.65961e2.factory.bin`, `littlefs-heltec-v4-r8-tft-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`heltec-wireless-tracker-v2/`](heltec-wireless-tracker-v2/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-heltec-wireless-tracker-v2-2.8.3.65961e2.bin`, `firmware-heltec-wireless-tracker-v2-2.8.3.65961e2.factory.bin`, `littlefs-heltec-wireless-tracker-v2-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`m5stack-cardputer-adv/`](m5stack-cardputer-adv/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-m5stack-cardputer-adv-2.8.3.65961e2.bin`, `firmware-m5stack-cardputer-adv-2.8.3.65961e2.factory.bin`, `littlefs-m5stack-cardputer-adv-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`picomputer-s3/`](picomputer-s3/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-picomputer-s3-2.8.3.65961e2.bin`, `firmware-picomputer-s3-2.8.3.65961e2.factory.bin`, `littlefs-picomputer-s3-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`picomputer-s3-tft/`](picomputer-s3-tft/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-picomputer-s3-tft-2.8.3.65961e2.bin`, `firmware-picomputer-s3-tft-2.8.3.65961e2.factory.bin`, `littlefs-picomputer-s3-tft-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`solarxiao_e22p/`](solarxiao_e22p/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-seeed_xiao_nrf52840_kit-v2.8.3.65961e2-ota.zip`, `firmware-solarxiao_e22p-2.8.3.65961e2-ota.zip`, `firmware-solarxiao_e22p-2.8.3.65961e2.hex`, `firmware-solarxiao_e22p-2.8.3.65961e2.uf2` |
| [`spicy_e22p_esp32s3/`](spicy_e22p_esp32s3/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-spicy_e22p_esp32s3-2.8.3.65961e2.bin`, `firmware-spicy_e22p_esp32s3-2.8.3.65961e2.factory.bin`, `littlefs-spicy_e22p_esp32s3-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`spicy_e22p_i2c/`](spicy_e22p_i2c/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-seeed_xiao_nrf52840_kit-v2.8.3.65961e2-ota.zip`, `firmware-spicy_e22p_i2c-2.8.3.65961e2-ota.zip`, `firmware-spicy_e22p_i2c-2.8.3.65961e2.hex`, `firmware-spicy_e22p_i2c-2.8.3.65961e2.uf2` |
| [`spicy_m33_esp32s3/`](spicy_m33_esp32s3/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-spicy_m33_esp32s3-2.8.3.65961e2.bin`, `firmware-spicy_m33_esp32s3-2.8.3.65961e2.factory.bin`, `littlefs-spicy_m33_esp32s3-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`spicy_m33_i2c/`](spicy_m33_i2c/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-seeed_xiao_nrf52840_kit-v2.8.3.65961e2-ota.zip`, `firmware-spicy_m33_i2c-2.8.3.65961e2-ota.zip`, `firmware-spicy_m33_i2c-2.8.3.65961e2.hex`, `firmware-spicy_m33_i2c-2.8.3.65961e2.uf2` |
| [`station-g2/`](station-g2/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-station-g2-2.8.3.65961e2.bin`, `firmware-station-g2-2.8.3.65961e2.factory.bin`, `littlefs-station-g2-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`station-g3/`](station-g3/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-station-g3-2.8.3.65961e2.bin`, `firmware-station-g3-2.8.3.65961e2.factory.bin`, `littlefs-station-g3-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`station-g3-waveshare-eth/`](station-g3-waveshare-eth/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-station-g3-waveshare-eth-2.8.3.65961e2.bin`, `firmware-station-g3-waveshare-eth-2.8.3.65961e2.factory.bin`, `littlefs-station-g3-waveshare-eth-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`t-beam-1w/`](t-beam-1w/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-t-beam-1w-2.8.3.65961e2.bin`, `firmware-t-beam-1w-2.8.3.65961e2.factory.bin`, `littlefs-t-beam-1w-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`t-deck/`](t-deck/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-t-deck-2.8.3.65961e2.bin`, `firmware-t-deck-2.8.3.65961e2.factory.bin`, `littlefs-t-deck-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`t-deck-tft/`](t-deck-tft/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-t-deck-tft-2.8.3.65961e2.bin`, `firmware-t-deck-tft-2.8.3.65961e2.factory.bin`, `littlefs-t-deck-tft-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`tbeam/`](tbeam/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-tbeam-2.8.3.65961e2.bin`, `firmware-tbeam-2.8.3.65961e2.factory.bin`, `littlefs-tbeam-2.8.3.65961e2.bin`, `mt-esp32-ota.bin` |
| [`tbeam-s3-core/`](tbeam-s3-core/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-tbeam-s3-core-2.8.3.65961e2.bin`, `firmware-tbeam-s3-core-2.8.3.65961e2.factory.bin`, `littlefs-tbeam-s3-core-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`tlora-pager/`](tlora-pager/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-tlora-pager-2.8.3.65961e2.bin`, `firmware-tlora-pager-2.8.3.65961e2.factory.bin`, `littlefs-tlora-pager-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
| [`tlora-t3s3/`](tlora-t3s3/) | `device-install.bat`, `device-install.sh`, `device-update.bat`, `device-update.sh`, `firmware-tlora-t3s3-v1-2.8.3.65961e2.bin`, `firmware-tlora-t3s3-v1-2.8.3.65961e2.factory.bin`, `littlefs-tlora-t3s3-v1-2.8.3.65961e2.bin`, `mt-esp32s3-ota.bin` |
