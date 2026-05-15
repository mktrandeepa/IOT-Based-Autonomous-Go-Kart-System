// ==========================================
// Line Follower Robot - ESP32 + WiFi Hand Stop
// ==========================================

#include <WiFi.h>
#include <WebServer.h>

// ==========================================
// WiFi Settings
// ==========================================
const char* ssid = "Tayana’s iphone";
const char* password = "012345678";

// Web Server Port
WebServer server(80);

// Hand Gesture Stop Flag
bool handStop = false;


// ==========================================
const int motor1Pin1 = 32;
const int motor1Pin2 = 13;
const int motor2Pin1 = 14;
const int motor2Pin2 = 27;


// ==========================================
const int ena = 33;
const int enb = 19;

const int MOTOR_SPEED = 255;


// ==========================================
const int irLeft  = 34;
const int irRight = 35;


// ==========================================
const int trigPin = 5;
const int echoPin = 18;

const int STOP_DISTANCE = 15;

// ==========================================
// Setup
// ==========================================
void setup() {

  // ==========================================
  // Motor Pins
  // ==========================================
  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  pinMode(motor2Pin1, OUTPUT);
  pinMode(motor2Pin2, OUTPUT);

  pinMode(ena, OUTPUT);
  pinMode(enb, OUTPUT);

  // ==========================================
  // Sensor Pins
  // ==========================================
  pinMode(irLeft, INPUT_PULLUP);
  pinMode(irRight, INPUT_PULLUP);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // ==========================================
  // Serial Monitor
  // ==========================================
  Serial.begin(115200);

  delay(1000);

  Serial.println("=================================");
  Serial.println("System Starting...");
  Serial.println("=================================");

  // ==========================================
  // WiFi Connect
  // ==========================================
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");

  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  // ==========================================
  // Web Server Routes
  // ==========================================

  // STOP Command
  server.on("/stop", []() {

    handStop = true;

    Serial.println("HAND STOP ACTIVATED");

    server.send(200, "text/plain", "STOP RECEIVED");
  });

  // GO Command
  server.on("/go", []() {

    handStop = false;

    Serial.println("HAND STOP RELEASED");

    server.send(200, "text/plain", "GO RECEIVED");
  });

  // Root Page
  server.on("/", []() {

    server.send(200, "text/plain", "ESP32 Line Follower Running");
  });

  // Start Server
  server.begin();

  Serial.println("Web Server Started");
  Serial.println("=================================");
}

// ==========================================
// Distance Function
// ==========================================
int getDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 25000);

  if (duration == 0) {
    return 999;
  }

  return (int)(duration * 0.034 / 2);
}

// ==========================================
// Main Loop
// ==========================================
void loop() {

  // Handle Web Requests
  server.handleClient();

  // Read Sensors
  int distance = getDistance();

  int L = digitalRead(irLeft);
  int R = digitalRead(irRight);

  // ==========================================
  // Serial Debug
  // ==========================================
  Serial.print("L:");
  Serial.print(L);

  Serial.print(" R:");
  Serial.print(R);

  Serial.print(" | Dist:");
  Serial.print(distance);

  Serial.print("cm");

  Serial.print(" | HandStop:");
  Serial.println(handStop);

  // ==========================================
  // 1. Hand Gesture STOP
  // ==========================================
  if (handStop == true) {

    stopMotors();

    return;
  }

  // ==========================================
  // 2. Ultrasonic STOP
  // ==========================================
  if (distance <= STOP_DISTANCE) {

    stopMotors();

    return;
  }

  // ==========================================
  // 3. Line Following Logic
  // ==========================================
  // Logic:
  // HIGH = Black Line
  // LOW  = White Surface

  if (L == HIGH && R == HIGH) {

    moveForward();
  }

  else if (L == LOW && R == HIGH) {

    swingLeft();
  }

  else if (L == HIGH && R == LOW) {

    swingRight();
  }

  else {

    stopMotors();
  }

  delay(1);
}

// ==========================================
// Move Forward
// ==========================================
void moveForward() {

  analogWrite(ena, MOTOR_SPEED);
  analogWrite(enb, MOTOR_SPEED);

  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, HIGH);

  digitalWrite(motor2Pin1, HIGH);
  digitalWrite(motor2Pin2, LOW);
}

// ==========================================
// Swing Left
// ==========================================
void swingLeft() {

  analogWrite(ena, 0);

  analogWrite(enb, MOTOR_SPEED);

  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, LOW);

  digitalWrite(motor2Pin1, HIGH);
  digitalWrite(motor2Pin2, LOW);
}

// ==========================================
// Swing Right
// ==========================================
void swingRight() {

  analogWrite(ena, MOTOR_SPEED);

  analogWrite(enb, 0);

  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, HIGH);

  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, LOW);
}

// ==========================================
// Stop Motors
// ==========================================
void stopMotors() {

  analogWrite(ena, 0);
  analogWrite(enb, 0);

  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, LOW);

  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, LOW);
}