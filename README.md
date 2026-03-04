# ESP32-S3 WebRTC RTC Dashboard

A professional, self-contained WebRTC-based communication system for the ESP32-S3. This project transforms your ESP32-S3 into a real-time communication server, hosting a secure web dashboard for peer-to-peer video/audio calls and instant messaging within your local network.

## 🚀 Features

- **Real-time WebRTC Communication**: High-performance peer-to-peer video and audio streaming directly between browsers.
- **Self-Hosted Signaling Server**: Integrated WebSocket-based signaling server running on the ESP32-S3 to manage peer connections.
- **Secure Communication**: Built-in support for HTTPS and SSL, ensuring secure access to camera and microphone peripherals.
- **Interactive Dashboard**: A modern, dark-themed UI hosted via SPIFFS, featuring:
  - Peer discovery and management.
  - Real-time instant messaging (Chat).
  - One-click video/audio call initiation and management.
  - Configurable call settings (Low bandwidth 240p mode, Audio-only mode).
- **Comprehensive Diagnostics**: Real-time system status monitoring (Wi-Fi, HTTPS, SPIFFS, WebSocket, and Peripheral status).

## 🛠 Hardware Requirements

- **ESP32-S3 Development Board** (e.g., ESP32-S3-WROOM-1).
- (Optional) External camera or microphone modules if not using built-in browser peripherals for testing.

## 💻 Software Prerequisites

- **ESP-IDF** (v5.0 or later recommended).
- A modern web browser with WebRTC support (Chrome, Firefox, Edge).

## 🔧 Setup and Installation

1. **Clone the Repository**:
   ```bash
   git clone https://github.com/ZayedOfficial/esp32-s3-webrtc-chat.git
   cd esp32-s3-webrtc-chat
   ```

2. **Set up ESP-IDF Environment**:
   Follow the standard [ESP-IDF Getting Started Guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/index.html) to set up your environment.

3. **Configure Wi-Fi**:
   Open `main/app_main.c` and update the `wifi_init_ap` function with your desired SSID and Password:
   ```c
   strcpy((char *)wifi_config.ap.ssid, "YourSSID");
   strcpy((char *)wifi_config.ap.password, "YourPassword");
   ```

4. **Build and Flash**:
   ```bash
   idf.py build
   idf.py -p <PORT> flash monitor
   ```

## 📖 Usage

1. Connect your computer or mobile device to the Wi-Fi access point created by the ESP32-S3 (Default: `ESP32S3-RTC`).
2. Open your browser and navigate to `https://192.168.4.1/`.
   - *Note: You may need to accept the self-signed certificate warning.*
3. Enter your name and click **Join**.
4. You will see other connected peers in the list. Click **Start Call** to initiate a WebRTC session.

## 🖼 Screenshots

| Dashboard Overview | Incoming Call | Active Session |
| :---: | :---: | :---: |
| ![Overview](https://raw.githubusercontent.com/ZayedOfficial/esp32-s3-webrtc-chat/main/docs/overview.png) | ![Incoming](https://raw.githubusercontent.com/ZayedOfficial/esp32-s3-webrtc-chat/main/docs/incoming.png) | ![Active](https://raw.githubusercontent.com/ZayedOfficial/esp32-s3-webrtc-chat/main/docs/active.png) |

---
*Developed by [Zayed Rehman](https://github.com/ZayedOfficial)*
