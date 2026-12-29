#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>

ESP8266WebServer server(80);

// Motor Pins
#define IN1 D1
#define IN2 D2
#define IN3 D5
#define IN4 D6
#define ENA D7
#define ENB D8

// Servo Pins
#define SERVO1_PIN D3   // Base
#define SERVO2_PIN D4   // Arm

Servo servo1;
Servo servo2;

int basePos = 90;
int armPos = 90;

// ================= MOTOR FUNCTIONS =================
void stopMotors() {
  Serial.println("STOP");
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void forward() {
  Serial.println("FORWARD");
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void backward() {
  Serial.println("BACKWARD");
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void left() {
  Serial.println("LEFT");
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void right() {
  Serial.println("RIGHT");
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

// ================= SERVO CONTROL =================
void baseLeft() {
  basePos = constrain(basePos - 10, 0, 180);
  servo1.write(basePos);
  Serial.println("Base Left");
}

void baseRight() {
  basePos = constrain(basePos + 10, 0, 180);
  servo1.write(basePos);
  Serial.println("Base Right");
}

void armUp() {
  armPos = constrain(armPos + 10, 0, 180);
  servo2.write(armPos);
  Serial.println("Arm Up");
}

void armDown() {
  armPos = constrain(armPos - 10, 0, 180);
  servo2.write(armPos);
  Serial.println("Arm Down");
}

// ================= WEB PAGE =================
String webpage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<style>
button {width:100px;height:50px;margin:5px;font-size:16px;}
</style>
</head>

<body style="text-align:center;">
<h2>🚗 Crane Robot Full Control</h2>

<h3>Movement</h3>
<button onclick="fetch('/forward')">Forward</button><br>
<button onclick="fetch('/left')">Left</button>
<button onclick="fetch('/stop')">Stop</button>
<button onclick="fetch('/right')">Right</button><br>
<button onclick="fetch('/backward')">Backward</button>

<h3>Base Rotation</h3>
<button onclick="fetch('/baseLeft')">Left</button>
<button onclick="fetch('/baseRight')">Right</button>

<h3>Arm Control</h3>
<button onclick="fetch('/armUp')">Up</button>
<button onclick="fetch('/armDown')">Down</button>

</body>
</html>
)rawliteral";

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);

  analogWrite(ENA, 200);
  analogWrite(ENB, 200);

  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);

  servo1.write(basePos);
  servo2.write(armPos);

  WiFi.softAP("CraneRobot", "12345678");

  Serial.println("WiFi Ready");
  Serial.println(WiFi.softAPIP());

  server.on("/", [](){ server.send(200, "text/html", webpage); });

  server.on("/forward", forward);
  server.on("/backward", backward);
  server.on("/left", left);
  server.on("/right", right);
  server.on("/stop", stopMotors);

  server.on("/baseLeft", baseLeft);
  server.on("/baseRight", baseRight);
  server.on("/armUp", armUp);
  server.on("/armDown", armDown);

  server.begin();
}

// ================= LOOP =================
void loop() {
  server.handleClient();
}