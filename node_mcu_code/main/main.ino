#include <ESP8266WiFi.h>
NEW SKETCH

#include <ESP8266WebServer.h>
#include <Servo.h>

// --- WiFi Credentials ---
const char* ssid = "REPLACE";//Replace with your wifi name 
const char* password = "REPLACE";//replace with your wifi password

// --- Motor Pins ---
#define IN1 D8
#define IN2 D7
#define IN3 D4
#define IN4 D3

// --- Servo Pin ---
#define SERVO_PIN D0

Servo servo;
ESP8266WebServer server(80);

// --- Setup ---
void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Connected!");
  Serial.print("IP: "); Serial.println(WiFi.localIP());

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopMotors();

  servo.attach(SERVO_PIN);
  servo.write(0); // Default closed position

  // --- Web Routes ---
  server.on("/", []() {
    String html = R"rawliteral(
    <html><body style='text-align:center;'>
    <h2>ESP8266 Motor + Servo Control</h2>
    <button onclick="fetch('/F')">Forward</button><br><br>
    <button onclick="fetch('/L')">Left</button>
    <button onclick="fetch('/S')">Stop</button>
    <button onclick="fetch('/R')">Right</button><br><br>
    <button onclick="fetch('/B')">Backward</button><br><br>
    <button onclick="fetch('/open')">Open Servo</button>
    <button onclick="fetch('/close')">Close Servo</button>
    </body></html>
    )rawliteral";
    server.send(200, "text/html", html);
  });

  // --- Motor Controls ---
  server.on("/F", []() { moveForward(); server.send(200, "text/plain", "Forward"); });
  server.on("/B", []() { moveBackward(); server.send(200, "text/plain", "Backward"); });
  server.on("/L", []() { turnLeft(); server.send(200, "text/plain", "Left"); });
  server.on("/R", []() { turnRight(); server.send(200, "text/plain", "Right"); });
  server.on("/S", []() { stopMotors(); server.send(200, "text/plain", "Stop"); });

  // --- Servo Controls ---
  server.on("/open", []() {
    servo.write(0);
    Serial.println("Servo opened (90°)");
    server.send(200, "text/plain", "Servo Opened (90°)");
  });
  server.on("/close", []() {
    servo.write(360);
    Serial.println("Servo closed (0°)");
    server.send(200, "text/plain", "Servo Closed (0°)");
  });

  server.begin();
  Serial.println("🚀 Server started.");
  Serial.println("Open this URL in browser: http://" + WiFi.localIP().toString());
}

// --- Loop ---
void loop() {
  server.handleClient();
}

// --- Motor Functions ---
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}