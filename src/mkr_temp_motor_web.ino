#include <WiFiNINA.h>
#include <Arduino_MKRENV.h>

// WiFi
char ssid[] = "StephenGalaxy";
char pass[] = "pvud8470";
WiFiServer server(80);

// Motor + Button
const int MOTOR_PIN = 5;
const int BUTTON_PIN = 3;
const int MEDIUM_SPEED = 150;

// RGB LED (must stay digitalWrite)
const int RED_PIN = 6;
const int GREEN_PIN = 7;
const int BLUE_PIN = 8;

// Thresholds
const float HOT_C = 30.0;
const float COLD_C = 10.0;

// Auto mapping range
const int MAP_MIN_C = 15;
const int MAP_MAX_C = 35;

// Data
float temperatureC = 0;
float humidityPct = 0;
float pressureKPa = 0;

// Simple temperature smoothing (student-friendly)
float filteredTemp = 0;
float alpha = 0.2; // 0.0 = no change, 1.0 = instant change

// Modes
String modeStr = "AUTO";     // "AUTO" or "MANUAL" or "BUTTON"
int manualSpeed = 120;
int motorSpeed = 0;

void setup() {
  Serial.begin(9600);
  while (!Serial);

  // ENV shield
  if (!ENV.begin()) {
    Serial.println("ENV shield failed!");
    while (1);
  }

  // Pins
  pinMode(MOTOR_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  // Connect WiFi
  Serial.println("Connecting to WiFi...");
  while (WiFi.begin(ssid, pass) != WL_CONNECTED) {
    Serial.println("Retrying WiFi...");
    delay(4000);
  }

  server.begin();
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Reconnect WiFi if needed (simple)
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi lost. Reconnecting...");
    while (WiFi.begin(ssid, pass) != WL_CONNECTED) {
      delay(4000);
    }
    Serial.print("Reconnected. IP: ");
    Serial.println(WiFi.localIP());
  }

  // Read sensors
  temperatureC = ENV.readTemperature();
  humidityPct = ENV.readHumidity();
  pressureKPa = ENV.readPressure();

  // Smooth temperature
  if (filteredTemp == 0) filteredTemp = temperatureC;
  filteredTemp = alpha * temperatureC + (1 - alpha) * filteredTemp;

  // RGB LED control (DO NOT CHANGE: digitalWrite only)
  if (temperatureC > HOT_C) {
    digitalWrite(RED_PIN, HIGH);
    digitalWrite(GREEN_PIN, LOW);
    digitalWrite(BLUE_PIN, LOW);
  } else if (temperatureC >= COLD_C) {
    digitalWrite(RED_PIN, LOW);
    digitalWrite(GREEN_PIN, HIGH);
    digitalWrite(BLUE_PIN, LOW);
  } else {
    digitalWrite(RED_PIN, LOW);
    digitalWrite(GREEN_PIN, LOW);
    digitalWrite(BLUE_PIN, HIGH);
  }

  // Motor control
  bool buttonPressed = (digitalRead(BUTTON_PIN) == LOW);

  if (buttonPressed) {
    motorSpeed = MEDIUM_SPEED;
    modeStr = "BUTTON";
  } else {
    if (modeStr == "MANUAL") {
      motorSpeed = constrain(manualSpeed, 0, 255);
    } else {
      motorSpeed = map((int)filteredTemp, MAP_MIN_C, MAP_MAX_C, 0, 255);
      motorSpeed = constrain(motorSpeed, 0, 255);
      modeStr = "AUTO";
    }
  }

  analogWrite(MOTOR_PIN, motorSpeed);

  // Serial output
  Serial.print("Temp: ");
  Serial.print(temperatureC);
  Serial.print(" C | Hum: ");
  Serial.print(humidityPct);
  Serial.print("% | Pres: ");
  Serial.print(pressureKPa);
  Serial.print(" kPa | FTemp: ");
  Serial.print(filteredTemp);
  Serial.print(" | Speed: ");
  Serial.print(motorSpeed);
  Serial.print(" | Mode: ");
  Serial.println(modeStr);

  // Web server
  WiFiClient client = server.available();
  if (client) {
    String req = client.readStringUntil('\n'); // first line only
    req.trim();

    // basic header cleanup
    while (client.available()) client.read();

    // Routing (simple)
    if (req.indexOf("GET /api/status") >= 0) {
      // JSON
      client.println("HTTP/1.1 200 OK");
      client.println("Content-Type: application/json");
      client.println("Connection: close");
      client.println();

      client.print("{\"temperatureC\":"); client.print(temperatureC);
      client.print(",\"humidityPct\":"); client.print(humidityPct);
      client.print(",\"pressureKPa\":"); client.print(pressureKPa);
      client.print(",\"filteredTempC\":"); client.print(filteredTemp);
      client.print(",\"motorSpeed\":"); client.print(motorSpeed);
      client.print(",\"mode\":\""); client.print(modeStr); client.print("\"");
      client.print(",\"uptimeSec\":"); client.print(millis() / 1000);
      client.print(",\"rssiDbm\":"); client.print(WiFi.RSSI());
      client.print("}");

    } else if (req.indexOf("GET /set?") >= 0) {
      // Example: /set?mode=manual&speed=200
      if (req.indexOf("mode=auto") >= 0) {
        modeStr = "AUTO";
      }
      if (req.indexOf("mode=manual") >= 0) {
        modeStr = "MANUAL";
      }

      int speedPos = req.indexOf("speed=");
      if (speedPos >= 0) {
        String s = req.substring(speedPos + 6);
        int end = s.indexOf(' ');
        if (end > 0) s = s.substring(0, end);
        manualSpeed = s.toInt();
        manualSpeed = constrain(manualSpeed, 0, 255);
      }

      client.println("HTTP/1.1 200 OK");
      client.println("Content-Type: text/html");
      client.println("Connection: close");
      client.println();
      client.println("<h3>Updated settings</h3>");
      client.println("<a href='/'>Back</a>");

    } else {
      // Dashboard
      client.println("HTTP/1.1 200 OK");
      client.println("Content-Type: text/html");
      client.println("Connection: close");
      client.println();

      client.println("<h2>MKR Temp Controlled Motor</h2>");
      client.print("Temperature: "); client.print(temperatureC); client.println(" C<br>");
      client.print("Humidity: "); client.print(humidityPct); client.println(" %<br>");
      client.print("Pressure: "); client.print(pressureKPa); client.println(" kPa<br>");
      client.print("Filtered Temp: "); client.print(filteredTemp); client.println(" C<br>");
      client.print("Motor Speed: "); client.print(motorSpeed); client.println("<br>");
      client.print("Mode: "); client.print(modeStr); client.println("<br>");
      client.print("RSSI: "); client.print(WiFi.RSSI()); client.println(" dBm<br><br>");

      client.println("<b>Controls</b><br>");
      client.println("<a href='/set?mode=auto'>Auto Mode</a><br>");
      client.println("<a href='/set?mode=manual&speed=120'>Manual 120</a><br>");
      client.println("<a href='/set?mode=manual&speed=200'>Manual 200</a><br><br>");

      client.println("JSON API: <a href='/api/status'>/api/status</a><br>");
      client.println("RGB: Red >30C, Green 10-30C, Blue <10C");
      client.println("<script>setTimeout(()=>location.reload(),2000);</script>");
    }

    delay(1);
    client.stop();
  }

  delay(200);
}
