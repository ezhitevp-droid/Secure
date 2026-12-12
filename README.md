# Secure IoT Device Using ESP32 and MQTT TLS

## Project Overview
This project demonstrates how to secure an ESP32-based IoT device using MQTT over TLS encryption.

The ESP32 collects temperature and humidity readings from a DHT22 sensor and publishes the data to a HiveMQ Cloud MQTT broker through an encrypted connection.

## Security Features
- MQTT over TLS using port 8883.
- Unique MQTT username and password.
- Trusted CA certificate verification.
- Separate credentials file.
- GitHub secrets protection using `.gitignore`.

## Hardware
- ESP32 DevKit V1
- DHT22 Temperature and Humidity Sensor

## Software
- Arduino IDE
- Wokwi Simulator
- HiveMQ Cloud
- PubSubClient Library
- DHT Sensor Library

## Working Principle
1. ESP32 connects to Wi-Fi.
2. ESP32 synchronizes its system clock.
3. A secure TLS connection is established with HiveMQ Cloud.
4. The broker certificate is verified.
5. The ESP32 authenticates using unique MQTT credentials.
6. Sensor readings are published every five seconds.

## Applications
- Smart home automation.
- Industrial IoT monitoring.
- Secure environmental monitoring.
- Connected embedded systems.

## Conclusion
This project demonstrates fundamental IoT security practices, including encrypted communication, authentication, certificate verification and protection of sensitive credentials.
