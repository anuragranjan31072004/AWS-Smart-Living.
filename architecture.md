# Architecture

Sensor inputs -> ESP32 -> MQTT/TLS -> AWS IoT Core -> IoT Rule -> Lambda/logging.

A trusted operator/application can publish `{"relay":"ON"}` or `{"relay":"OFF"}` to `smartliving/<device-id>/command`; the ESP32 validates the command and drives its relay output.

RSSI-based presence is only a rough heuristic. Thresholds and sensor conversions require calibration. This is not a certified alarm or safety controller.
