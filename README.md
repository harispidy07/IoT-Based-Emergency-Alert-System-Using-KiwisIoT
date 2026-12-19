# IoT-Based Emergency Alert System Using KiwisIoT 🚨

## 🚀 About the Project

The **IoT-Based Emergency Alert System** is an IoT project designed to send emergency alerts with GPS location information using an ESP8266 NodeMCU and NEO-6M GPS module.

The system includes an SOS push button that allows users to activate an emergency alert. When the button is pressed, the ESP8266 processes the emergency signal, activates a buzzer, and sends the GPS location and emergency status to the KiwisIoT cloud platform through Wi-Fi.

Users can remotely monitor emergency information through the KiwisIoT dashboard.

## ✨ Features

- SOS push-button emergency activation.
- GPS-based geographical location tracking.
- Real-time emergency status monitoring.
- Audible alert using an active buzzer.
- GPS connection status monitoring.
- Cloud-based monitoring using KiwisIoT.
- Wireless data transmission through Wi-Fi.

## 🛠️ Hardware Components

- ESP8266 NodeMCU
- NEO-6M GPS Module
- SOS Push Button
- Active Buzzer
- Transistor Driver for Buzzer
- Connecting Wires
- USB Cable
- Wi-Fi Router or Mobile Hotspot

## 🔌 Circuit Connections

| Component                  | ESP8266 NodeMCU         |
| -------------------------- | ----------------------- |
| GPS TX                     | D5 (GPIO14)             |
| GPS RX                     | D6 (GPIO12)             |
| SOS Push Button            | D1 (GPIO5)              |
| Active Buzzer Driver       | D2 (GPIO4)              |
| GPS VCC                    | Supported module supply |
| GPS GND                    | GND                     |
| Push Button Other Terminal | GND                     |
| Buzzer Driver GND          | Common GND              |

**Note:** The SOS push button uses the ESP8266 internal pull-up configuration (`INPUT_PULLUP`). The buzzer should be connected through a suitable transistor driver rather than directly drawing excessive current from an ESP8266 GPIO pin. Check the GPS module's voltage requirements before connecting it.

## ☁️ KiwisIoT Dashboard

The KiwisIoT platform is used to receive and monitor emergency information remotely.

The project uses the following dashboard channels:

| Channel | Data             | Type    |
| ------- | ---------------- | ------- |
| 0       | GPS Location     | String  |
| 1       | GPS Status       | String  |
| 2       | Emergency Status | String  |
| 3       | Buzzer Status    | Numeric |

The dashboard helps users monitor the GPS location, GPS availability, emergency activation status, and buzzer condition.

## ⚙️ How It Works

1. The ESP8266 NodeMCU initializes the GPS module and connects to Wi-Fi.
2. The NEO-6M GPS module receives satellite signals and provides geographical coordinates.
3. The ESP8266 continuously reads GPS information.
4. When the SOS push button is pressed, the emergency state is activated and remains latched until the device is restarted.
5. The active buzzer is activated to provide a local audible alert.
6. The ESP8266 sends the GPS location, GPS status, emergency status, and buzzer status to KiwisIoT.
7. Users can monitor the emergency information through the cloud dashboard.

## 💻 Software Requirements

- Arduino IDE
- ESP8266 Board Package
- TinyGPSPlus Library
- SoftwareSerial Library
- KiwisIoT Library

The KiwisIoT library is included in the GitHub repository.

## 🚀 Applications

- Personal emergency alert prototypes
- Outdoor safety monitoring
- GPS-based emergency notification projects
- Educational IoT safety applications
- Remote emergency status monitoring

## 🔮 Future Improvements

- SMS emergency notifications using a GSM module.
- Mobile application integration.
- Map-based GPS location visualization.
- Battery backup and low-battery monitoring.
- Additional emergency buttons.
- Cellular connectivity for areas without Wi-Fi.

## ⚠️ Disclaimer

This project is an educational IoT prototype and is not a certified emergency response or personal safety device. It depends on GPS reception and an available internet-connected Wi-Fi network for cloud updates. GPS reception may be limited indoors, and cloud alerts may not be delivered when connectivity is unavailable.

Do not rely on this prototype as a replacement for official emergency services or certified safety equipment.

## 📖 Project Tutorial

For the complete project explanation, hardware connections, Arduino code, and implementation procedure, visit the Hackster tutorial:

[**IoT-Based Emergency Alert System Using KiwisIoT**](https://www.hackster.io/harispidy07/iot-based-emergency-alert-system-using-kiwisiot-a3cc79)

## 🔗 Useful KiwisIoT Links

- **KiwisIoT Website:** [https://kiwisiot.in/](https://kiwisiot.in/)
- **KiwisIoT Example Projects:** [https://github.com/Kiwistron/KiwisIoT-Projects](https://github.com/Kiwistron/KiwisIoT-Projects)

---

⭐ If you find this project useful, feel free to explore, learn, and build your own IoT-based emergency monitoring applications!

**Developed using ESP8266, NEO-6M GPS, SOS Push Button, and KiwisIoT.**
