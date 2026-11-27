# AWS-Enabled Smart Living Framework

**Starter repository** based on the project summary in this conversation. It is not a recovered copy of your original code. Hardware details, sensor calibration, and AWS configuration must be verified against your actual implementation.

## Features
- ESP32 telemetry publishing to AWS IoT Core over MQTT/TLS
- Example temperature and air-quality/smoke sensor inputs
- Basic RSSI-based HOME/AWAY estimate (experimental, unreliable for security)
- MQTT relay command topic
- Example AWS IoT rule and Lambda telemetry handler

## Assumed prototype
ESP32; analog temperature and air-quality inputs; relay driver; AWS IoT Core; optional Lambda. Replace assumptions with your actual components and measured results.

## Layout
- `firmware/esp32_smart_living/esp32_smart_living.ino` — ESP32 starter firmware
- `cloud/iot/` — example IoT policy and SQL rule
- `cloud/lambda/telemetry_handler.py` — event validation/logging
- `docs/` — architecture and setup checklist

## MQTT
Telemetry: `smartliving/<device-id>/telemetry`
Command: `smartliving/<device-id>/command`

Telemetry JSON fields include device ID, temperature, raw air-quality value, smoke alert, presence estimate, RSSI, relay state, and uptime. Commands: `{"relay":"ON"}` or `{"relay":"OFF"}`.

## Safety and security
Never commit Wi-Fi passwords, certificates, or private keys. Use least-privilege IoT policies. Do not connect mains voltage directly to the ESP32 or breadboard; use an appropriately rated, enclosed, isolated relay system and qualified supervision. This is an educational prototype, not a certified alarm or safety system.
