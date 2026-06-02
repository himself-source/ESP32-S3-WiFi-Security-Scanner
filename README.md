# ESP32 WiFi Security Lab

Embedded IoT security lab running on ESP32.

## Description

This project turns an ESP32-S3 into a standalone WiFi security lab that:

- Creates its own WiFi network (Access Point)
- Scans nearby WiFi networks
- Displays results on a web dashboard
- Exposes data through a JSON API

---

## Features

- Access Point mode (no router required)
- WiFi network scanning
- RSSI analysis
- Encryption detection
- Web dashboard interface
- REST API endpoint

---

## Access

SSID: ESP32-SEC-LAB  
Password: 12345678  

Web: http://192.168.4.1  

API: http://192.168.4.1/api  

---

## Tech Stack

- ESP32-S3
- Arduino Framework
- WiFi API
- WebServer library

---

## Architecture

ESP32
 ├── Access Point
 ├── WiFi Scanner
 ├── Web Server
 └── JSON API

---

## Future improvements

- Real-time updates (WebSockets)
- Charts (RSSI history)
- BLE scanning integration
- SD card logging
- Authentication system

---

## Author

Embedded Systems & IoT Security Enthusiast (Himself-src)
