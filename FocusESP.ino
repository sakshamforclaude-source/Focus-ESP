// FocusESP V1 | Seeed Studio XIAO ESP32-C6 | Arduino-ESP32 3.x
// Local bench demo: the phone joins this board's Wi-Fi. No cloud or router.
// Serial monitor at 115200: send ? for connection details. Keep password private.
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <esp_random.h>
#include <esp_timer.h>

static_assert(D8 == 19, "Select Seeed Studio XIAO ESP32C6");
constexpr uint8_t MOTOR = D8;  // U1 pad 9 -> gate resistor -> N-MOSFET
constexpr uint32_t PULSE_MS = 200;
constexpr uint32_t COOLDOWN_MS = 10000;
WebServer server(80);
esp_timer_handle_t cutoff = nullptr;
bool started = false;
bool hasBuzzed = false;
uint32_t lastBuzz = 0;
String password;

void motorOff(void *) {
  digitalWrite(MOTOR, LOW);
}

void showConnection() {
  Serial.println("Wi-Fi: FocusESP-V1");
  Serial.print("Password: ");
  Serial.println(password);
  Serial.print("Host: ");
  Serial.println(WiFi.softAPIP());
  Serial.println("Port: 80 | Mock mode: OFF");
}

bool loadPassword() {
  Preferences prefs;
  if (!prefs.begin("focusesp", false)) return false;
  password = prefs.getString("apkey", "");
  if (password.length() != 16) {
    const char alphabet[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
    password = "";
    for (int i = 0; i < 16; ++i) password += alphabet[esp_random() & 31];
    if (password.length() != 16 || prefs.putString("apkey", password) != 16) {
      prefs.end();
      return false;
    }
  }
  prefs.end();
  return true;
}

void reply(int code, const char *body) {
  server.sendHeader("Cache-Control", "no-store");
  server.send(code, "text/plain", body);
}

void buzz() {
  const uint32_t now = millis();
  if (hasBuzzed && uint32_t(now - lastBuzz) < COOLDOWN_MS) {
    reply(429, "Cooldown active");
    return;
  }
  // Timer runs separately from HTTP handling, even if a client stalls.
  digitalWrite(MOTOR, HIGH);
  if (esp_timer_start_once(cutoff, PULSE_MS * 1000ULL) != ESP_OK) {
    motorOff(nullptr);
    reply(503, "Motor timer failed");
    return;
  }
  lastBuzz = now;
  hasBuzzed = true;
  reply(200, "Vibration triggered");
}

void setup() {
  pinMode(MOTOR, OUTPUT);
  motorOff(nullptr);
  Serial.begin(115200);
  pinMode(3, OUTPUT);   // XIAO RF switch enable
  digitalWrite(3, LOW);
  delay(100);
  pinMode(14, OUTPUT);
  digitalWrite(14, LOW); // onboard antenna
  esp_timer_create_args_t args = {};
  args.callback = motorOff;
  args.name = "motor_off";
  if (esp_timer_create(&args, &cutoff) != ESP_OK) return;
  if (!WiFi.mode(WIFI_AP) || !loadPassword()) return;
  if (!WiFi.softAP("FocusESP-V1", password.c_str(), 1, false, 1)) return;
  server.on("/health", HTTP_GET, []() { reply(200, "FocusESP ready"); });
  server.on("/buzz", HTTP_GET, buzz);
  server.onNotFound([]() { reply(404, "Unknown route"); });
  server.begin();
  started = true;
  showConnection();
}

void loop() {
  if (!started) {
    motorOff(nullptr);
    Serial.println("Startup failed. Motor disabled. Check board and reset.");
    delay(2000);
    return;
  }
  if (Serial.available() && Serial.read() == '?') showConnection();
  server.handleClient();
  delay(2);
}
