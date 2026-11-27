# Setup checklist

1. Confirm the exact ESP32 board, sensor models, pinout, sensor protocol, relay active level, and calibration.
2. Install Arduino IDE, ESP32 board support, PubSubClient, and ArduinoJson.
3. Create an AWS IoT Thing and device certificate. Configure endpoint, root CA, certificate, and key locally; never commit credentials.
4. Apply a device-specific least-privilege policy based on `cloud/iot/IoTPolicy.example.json`, replacing placeholders.
5. Create an IoT rule from `cloud/iot/IoTRule.example.sql`, attach a Lambda action, and grant IoT permission to invoke it.
6. Test sensor data over Serial and MQTT; confirm Lambda events in CloudWatch Logs.
7. Test relay control with a low-voltage indicator before any appliance.

Replace all assumptions with your actual project details before presenting this as the completed implementation. Do not connect mains voltage directly to an ESP32 or breadboard; use a properly rated, enclosed, isolated switching system with qualified supervision.
