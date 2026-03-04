# ESP32-S3 WebRTC Dashboard

A high-performance, standalone WebRTC-based communication system for the ESP32-S3. This project leverages the ESP-IDF framework to host a secure, real-time communication dashboard for local peer-to-peer video/audio calls and instant messaging.

## 🚀 Features

- **Real-time WebRTC Communication**: Peer-to-peer video and audio streaming directly between browsers.
- **Integrated Signaling Server**: Embedded WebSocket server for seamless peer discovery and call signaling.
- **Secure HTTPS Access**: Pre-configured with SSL/TLS certificates for browser peripheral access (camera/mic).
- **Responsive Dashboard UI**: A modern, dark-themed interface with:
  - Dynamic Peer Discovery & Management.
  - Real-time Instant Messaging (Chat).
  - One-click Video/Audio Call management.
  - Configurable call modes (240p/Audio-only).
- **System Diagnostics**: Real-time monitoring of Wi-Fi, SPIFFS, and RTC connection status.

## 🖼 Screenshots

| Browser Permissions | Incoming Call Notification | Active WebRTC Session |
| :---: | :---: | :---: |
| ![Permissions](docs/permissions.png) | ![Incoming](docs/incoming.png) | ![Active Session](docs/active.png) |

## 🛠 Hardware & Software

- **Hardware**: ESP32-S3 Development Board (WROOM-1).
- **Firmware**: Built with ESP-IDF (v5.1+).
- **Browser**: Chrome, Firefox, or Edge with WebRTC support.

## 🔧 Installation & Setup

1. **Clone the repository**:
   ```bash
   git clone https://github.com/ZayedOfficial/esp32-s3-webrtc-chat.git
   cd esp32-s3-webrtc-chat
   ```

2. **Set up ESP-IDF Environment**:
   ```bash
   # Windows
   cd esp-idf
   .\export.ps1
   cd ..\firmware
   ```

3. **Configure & Build**:
   ```bash
   idf.py build
   idf.py -p <PORT> flash monitor
   ```

4. **Accessing the Dashboard**:
   - Connect to the Wi-Fi AP: `esp` (Password: `password`).
   - Open browser: `https://192.168.4.1/`.
   - *Accept the self-signed certificate warning.*

## 📜 License

This project is licensed under the [MIT License](LICENSE).

---
*Created by [Zayed Rehman](https://github.com/ZayedOfficial)*
