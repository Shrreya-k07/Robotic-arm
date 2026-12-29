# Robotic Arm (Wi-Fi Crane Robot)

An **ESP8266** Wi-Fi controlled mobile crane / robotic arm with an embedded web interface for driving the robot, rotating the base, and raising/lowering the arm.

## Hardware & Pinout (NodeMCU / ESP8266)

| Component | ESP8266 Pin |
| --- | --- |
| Motor `IN1` / `IN2` | `D1`, `D2` |
| Motor `IN3` / `IN4` | `D5`, `D6` |
| Motor `ENA` / `ENB` | `D7`, `D8` |
| Base Servo (`SERVO1_PIN`) | `D3` |
| Arm Servo (`SERVO2_PIN`) | `D4` |

## Web Control Interface

- Starts a Wi-Fi Access Point:
  - **SSID:** `CraneRobot`
  - **Password:** `12345678`
- Serves a web UI on port `80` with HTTP endpoints:
  - Movement: `/forward`, `/backward`, `/left`, `/right`, `/stop`
  - Base Rotation: `/baseLeft`, `/baseRight`
  - Arm Control: `/armUp`, `/armDown`

## Files

- `Robotic_arm.ino` — ESP8266 firmware & web server.
- `Picture3.jpg` and `WhatsApp Image 2026-03-21 at 14.49.14.jpeg` — Project photos.

## Getting Started

1. Install the **ESP8266** board package in the Arduino IDE.
2. Open `Robotic_arm.ino`, select your ESP8266 board (e.g. NodeMCU 1.0), and upload.
3. Connect to the `CraneRobot` Wi-Fi network and open `http://192.168.4.1` in a browser.
