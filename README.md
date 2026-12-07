# ESP32-C3 PC Controller

An ESP32-C3-based PC power control panel that provides remote power management, fan control, and PC status monitoring through a web dashboard and Blynk integration.

![how-to-connect](./data/images/how-to-connect.png)

Demo:

![demo](./data/images/demo.png)

## Features

### 1. Hardware Control

- **PC Power Control:** Simulates the physical PC power button using a momentary relay.
- **Fan Control:** Controls a fan or other connected device using a maintained relay.
- **LED Indicator:** Provides visual feedback for device operations.
- **PC Status Monitoring:** Reads an analog signal to determine the PC's operating status.

### 2. PC Status Monitoring

The system monitors the PC through an analog input and classifies its operating state into three conditions:

- `ON`: The PC is powered on.
- `OFF`: The PC is powered off.
- `UNPLUGGED`: No valid signal is detected.

The classification is configurable through `PC_STATUS_ON_THRESHOLD`.

### 3. Web Dashboard

- Remote PC power control.
- Fan relay control.
- Real-time PC operating status.
- Relay state monitoring.
- Wi-Fi connection information.
- Responsive web interface.

The dashboard communicates with the ESP32 through RESTful APIs and periodically retrieves system status without reloading the page.

### 4. RESTful API

The ESP32 provides a versioned REST API under `/api/v1`.

| Method | Endpoint | Description |
|---|---|---|
| `GET` | `/api/v1/status` | Retrieve overall system status |
| `GET` | `/api/v1/pc/status` | Retrieve PC operating status |
| `GET` | `/api/v1/relays` | Retrieve all relay states |
| `GET` | `/api/v1/relays/1` | Retrieve PC power relay state |
| `GET` | `/api/v1/relays/2` | Retrieve fan relay state |
| `POST` | `/api/v1/relays/1/press` | Simulate a PC power button press |
| `PUT` | `/api/v1/relays/2` | Set fan relay state |

Example response from `GET /api/v1/status`:

```json
{
  "success": true,
  "data": {
    "relays": {
      "1": {
        "state": "IDLE",
        "held": false
      },
      "2": {
        "state": "ON"
      }
    },
    "pc": {
      "raw_value": 0,
      "status": "OFF"
    },
    "device": {
      "uptime": 3600,
      "wifi": {
        "connected": true,
        "ip": "192.168.1.100"
      }
    }
  }
}
```

### 5. Blynk Integration

The system integrates with Blynk for remote monitoring and control.

| Virtual Pin | Function |
|---|---|
| `V0` | PC operating status |
| `V1` | PC power button |
| `V2` | Force shutdown (5-second press) |
| `V3` | Fan relay control |

Additional features:

- Synchronizes relay states with Blynk.
- Periodically pushes PC status.
- Monitors Blynk connectivity.
- Automatically attempts reconnection.
- Restarts the ESP32 if Blynk remains disconnected for more than five minutes.

### 6. Wi-Fi Connectivity

- Connects to a configured Wi-Fi network in Station mode.
- Monitors Wi-Fi connectivity.
- Attempts automatic reconnection when the connection is lost.

---

## System Architecture

The project follows a modular architecture that separates hardware control, application logic, network services, and the web interface.

```text
                  ESP32-C3
                      |
          +-----------+-----------+
          |           |           |
       Modules     Services    Hardware
          |           |           |
       - Relay     - Wi-Fi     - Relay 1
       - PC Status - Blynk     - Relay 2
       - LED       - Web       - LED
                   - REST API  - Analog Input
                       |
                 Web Dashboard
                       |
                    LittleFS
```

## Project Structure

```text
ESP32-PC-Power-Panel/
├── ESP32-PC-Power-Panel.ino
│
├── src/
│   ├── configs/
│   │   ├── wifi.h
│   │   ├── blynk.h
│   │   ├── esp.h
│   │   └── config.h
│   │
│   ├── modules/
│   │   ├── relay/
│   │   │   ├── relay.h
│   │   │   └── relay.cpp
│   │   ├── pc_status/
│   │   │   ├── pc_status.h
│   │   │   └── pc_status.cpp
│   │   └── led/
│   │       ├── led.h
│   │       └── led.cpp
│   │
│   └── services/
│       ├── wifi/
│       ├── blynk/
│       ├── web/
│       └── api/
│
└── data/
    ├── index.html
    ├── css/
    │   └── style.css
    └── js/
        └── app.js
```

### Directory Description

| Directory | Responsibility |
|---|---|
| `configs/` | Hardware, Wi-Fi, Blynk, and application configuration |
| `modules/` | Hardware control and core application logic |
| `services/wifi/` | Wi-Fi connection management |
| `services/blynk/` | Blynk integration and synchronization |
| `services/web/` | HTTP server and dashboard delivery |
| `services/api/` | RESTful API endpoints |
| `data/` | HTML, CSS, and JavaScript assets |

---

## Hardware Requirements

- ESP32-C3 development board.
- Two relay channels.
- LED indicator.
- Analog input signal for PC power-state detection.
- Appropriate power supply and wiring.

### Relay Functions

| Component | Operation |
|---|---|
| Relay 1 | Momentary PC power button control |
| Relay 2 | Maintained fan or auxiliary device control |

**Note:** Verify the relay module's voltage, current rating, and electrical isolation before connecting it to PC hardware.

---

## Software Requirements

- Arduino IDE.
- ESP32 Arduino Core.
- ArduinoJson 7.
- Blynk Library.
- LittleFS filesystem support.

## Installation and Configuration

### 1. Clone the Repository

```bash
git clone https://github.com/nguyenhung1903/esp32-pc-power-panel.git
cd esp32-pc-power-panel
```

### 2. Configure Wi-Fi

Edit `src/configs/wifi.h`:

```cpp
#define SECRET_SSID "YOUR_WIFI_SSID"
#define SECRET_PASS "YOUR_WIFI_PASSWORD"
```

### 3. Configure Blynk

Edit `src/configs/blynk.h` and provide your Blynk authentication token and required configuration.

### 4. Configure Hardware

Edit the files under `src/configs/` to match your ESP32-C3 board, GPIO assignments, relay configuration, and PC status threshold.

### 5. Upload Firmware

1. Open `ESP32-PC-Power-Panel.ino` in Arduino IDE.
2. Select the appropriate ESP32-C3 board.
3. Install the required libraries.
4. Compile and upload the firmware.

### 6. Upload Web Assets to LittleFS (Disabled)

The web interface is stored in the `data/` directory.

Upload the contents of `data/` to the ESP32 LittleFS filesystem using a compatible filesystem uploader.

The resulting filesystem paths are:

```text
/index.html
/css/style.css
/js/app.js
```

**Important:** The `data/` directory is the local source directory. Files are accessed from the ESP32 using LittleFS paths, not the original computer directory.

---

## Usage

After successfully uploading the firmware and filesystem:

1. Power on the ESP32-C3.
2. Connect to the configured Wi-Fi network.
3. Find the ESP32 IP address through the Serial Monitor or Blynk.
4. Open the IP address in a web browser.

```text
http://ESP32_IP_ADDRESS/
```

The dashboard provides access to PC power control, fan control, and system monitoring.

### API Example

Retrieve the current system status:

```bash
curl http://ESP32_IP_ADDRESS/api/v1/status
```

Set the fan relay to ON:

```bash
curl -X PUT \
  http://ESP32_IP_ADDRESS/api/v1/relays/2 \
  -H "Content-Type: application/json" \
  -d '{"state": true}'
```

## License

This project is intended for personal use and educational purposes.
