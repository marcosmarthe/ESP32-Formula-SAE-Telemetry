# ESP32 WiFi → UART Formula SAE Telemetry

ESP32-based wireless bridge for **Formula SAE telemetry systems**, providing bidirectional communication between a UART interface and a TCP connection over Wi-Fi.

## Overview

This project uses an **ESP32** to create a transparent communication bridge between a UART device and a TCP client connected through Wi-Fi.

The ESP32 receives data from the UART interface and forwards it to a TCP client. Data received from the TCP client is sent back through the UART interface.

```text
        UART Device
             │
             │ 115200 baud
             ▼
        ┌───────────┐
        │   ESP32   │
        │           │
        │ UART ↔ TCP│
        └─────┬─────┘
              │
           Wi-Fi
              │
              ▼
       TCP Telemetry
          Client
```

The bridge is designed to be simple and lightweight, allowing existing UART-based telemetry equipment to communicate wirelessly without requiring significant changes to the original system.

## Features

* ESP32 Wi-Fi connectivity
* TCP server on port `5000`
* Bidirectional UART ↔ TCP communication
* Transparent byte forwarding
* UART communication at `115200 baud`
* Wi-Fi 2.4 GHz support
* Serial Monitor debugging
* Suitable for automotive and Formula SAE telemetry applications

## Hardware

* ESP32 development board
* UART-compatible telemetry device
* 2.4 GHz Wi-Fi network

### UART Connections

| ESP32   | UART |
| ------- | ---- |
| GPIO 17 | RX   |
| GPIO 16 | TX   |
| GND     | GND  |

UART configuration:

```text
Baud rate: 115200
Data bits: 8
Parity: None
Stop bits: 1
```

## Configuration

Change the Wi-Fi credentials in the source code:

```cpp
const char* ssid = "WiFI NAME";
const char* password = "password";
```

The ESP32 starts a TCP server on:

```text
Port: 5000
```

After connecting to the Wi-Fi network, the ESP32 displays its IP address in the Serial Monitor.

Example:

```text
WiFi conectado!
IP do ESP32: 192.168.1.100
Servidor TCP iniciado
Porta: 5000
```

The telemetry software or TCP client can then connect to:

```text
192.168.1.100:5000
```

using the IP address assigned to the ESP32.

## Data Flow

### UART → Wi-Fi

Any byte received through `Serial2` is immediately forwarded to the connected TCP client.

```text
Telemetry ECU
     ↓
   UART
     ↓
   ESP32
     ↓
   TCP/Wi-Fi
     ↓
Telemetry Software
```

### Wi-Fi → UART

Data received from the TCP client is sent directly to the UART device.

```text
Telemetry Software
     ↓
   TCP/Wi-Fi
     ↓
   ESP32
     ↓
   UART
     ↓
Telemetry ECU
```

The bridge does not modify or interpret the data, making it suitable for protocols where the original byte stream must be preserved.

## Serial Monitor

The ESP32 also mirrors transmitted and received bytes to the USB Serial interface at:

```text
115200 baud
```

This can be useful for debugging the telemetry communication.

## Version

**V1.0**

Initial version implementing a bidirectional Wi-Fi/TCP to UART bridge.

## Application

Originally developed for use in a **Formula SAE telemetry system**, where wireless communication can be useful for transmitting vehicle data from an embedded system to a laptop or telemetry application.

Possible applications include:

* ECU data transmission
* Vehicle telemetry
* Sensor data streaming
* Race data acquisition
* Wireless debugging
* UART protocol bridging

## License

This project is licensed under the GNU General Public License v3.0 (GPL-3.0).

See the [LICENSE](LICENSE) file for the full license text
