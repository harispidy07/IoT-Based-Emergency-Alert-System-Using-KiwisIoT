#include <KiwisIoT.h>
#include <TinyGPSPlus.h>
#include <SoftwareSerial.h>

// Wi-Fi configuration
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT topic
const char* topic = "YOUR_KIWISIOT_TOPIC";

// Initialize KiwisIoT
KiwisIoT kiwisiot(ssid, pass, topic);

// GPS configuration
#define GPS_RX D5
#define GPS_TX D6

SoftwareSerial gpsSerial(GPS_RX, GPS_TX);

TinyGPSPlus gps;

// SOS and buzzer pins
#define SOS_BUTTON D1
#define BUZZER_PIN D2

// Timing configuration
const unsigned long debounceTime = 300;
const unsigned long gpsSendInterval = 5000;
const unsigned long sendInterval = 1000;

// Button monitoring
bool emergencyActive = false;
bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;

// GPS information
double latitude = 0.0;
double longitude = 0.0;

bool gpsFixAvailable = false;

// Dashboard timing
unsigned long lastSendTime = 0;
unsigned long lastGpsSendTime = 0;

// Status variables
String gpsStatus = "NO GPS FIX";
String emergencyStatus = "NORMAL";

void setup() {

  Serial.begin(115200);

  // GPS serial communication
  gpsSerial.begin(9600);

  // Button and buzzer configuration
  pinMode(SOS_BUTTON, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  // Initialize KiwisIoT
  kiwisiot.begin();

  Serial.println("IoT Emergency Alert System Started");
}

void loop() {

  // Maintain KiwisIoT communication
  kiwisiot.run();

  unsigned long currentTime = millis();

  // Read incoming GPS information
  while (gpsSerial.available()) {

    gps.encode(gpsSerial.read());
  }

  // Update GPS information when valid
  if (gps.location.isValid()) {

    latitude = gps.location.lat();
    longitude = gps.location.lng();

    gpsFixAvailable = true;

    gpsStatus = "GPS FIX";
  }

  // Read SOS button
  bool buttonReading = digitalRead(SOS_BUTTON);

  // Detect button state change
  if (buttonReading != lastButtonReading) {

    lastDebounceTime = currentTime;
  }

  // Confirm stable button state
  if (currentTime - lastDebounceTime >= debounceTime) {

    if (buttonReading != stableButtonState) {

      stableButtonState = buttonReading;

      // Activate emergency on button press
      if (stableButtonState == LOW) {

        emergencyActive = true;

        Serial.println("EMERGENCY ACTIVATED");
      }
    }
  }

  lastButtonReading = buttonReading;

  // Update emergency status
  if (emergencyActive) {

    emergencyStatus = "EMERGENCY ACTIVE";

    digitalWrite(BUZZER_PIN, HIGH);

  } else {

    emergencyStatus = "NORMAL";

    digitalWrite(BUZZER_PIN, LOW);
  }

  // Send GPS location periodically
  if (currentTime - lastGpsSendTime >= gpsSendInterval) {

    lastGpsSendTime = currentTime;

    if (gpsFixAvailable) {

      String location =
        String(latitude, 6) + "," +
        String(longitude, 6);

      kiwisiot.send("0", location);

    } else {

      kiwisiot.send("0", "NO GPS FIX");
    }

    kiwisiot.send("1", gpsStatus);
  }

  // Send emergency information
  if (currentTime - lastSendTime >= sendInterval) {

    lastSendTime = currentTime;

    // Channel 2: Emergency status
    kiwisiot.send("2", emergencyStatus);

    // Channel 3: Buzzer status
    kiwisiot.send("3", emergencyActive ? 1 : 0);

    // Serial Monitor output
    Serial.println("-----------------------");

    Serial.print("GPS Status: ");
    Serial.println(gpsStatus);

    if (gpsFixAvailable) {

      Serial.print("Latitude: ");
      Serial.println(latitude, 6);

      Serial.print("Longitude: ");
      Serial.println(longitude, 6);
    }

    Serial.print("Emergency Status: ");
    Serial.println(emergencyStatus);

    Serial.print("Buzzer: ");
    Serial.println(emergencyActive ? "ON" : "OFF");
  }
}