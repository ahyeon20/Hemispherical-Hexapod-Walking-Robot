#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

//==============================================================
// 0. 함수 원형 선언 (Function Prototypes)
//==============================================================
void handleRoot();
void handleForward();
void handleBackward();
void handleLeft();
void handleRight();
void handleRollForward();
void handleRollBackward();
void handleStop();
void handleNotFound();

//==============================================================
// 1. 설정 및 전역 변수
//==============================================================

// Wi-Fi AP 설정
const char* WIFI_SSID = "ESP32_Control_Robot";
const char* WIFI_PASS = "password123";
WebServer server(80);

// PCA9685 설정
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// 서보 펄스 범위
#define SERVOMIN 150
#define SERVOMAX 600
#define SERVOFREQ 50
#define NUM_SERVOS 12

// 보행 파라미터
const int l1 = 80;
const int l2 = 60;
const int h = 50;
const int s = 20;
int m=60;
int p=60;

int t1=30;
int t=50;

// 동작 제어 변수
int walkState = 0;
unsigned long previousMillis = 0;
const long interval = 500;

// moveCommand: 0=정지 1=앞 2=뒤 3=좌 4=우 5=앞구르기 6=뒤구르기
int moveCommand = 0;


//==============================================================
// 4. Setup / Loop
//==============================================================

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);
  pwm.begin();
  pwm.setPWMFreq(SERVOFREQ);

  setAllServosAngle(90);

  WiFi.softAP(WIFI_SSID, WIFI_PASS);
  Serial.print("AP IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/forward", handleForward);
  server.on("/backward", handleBackward);
  server.on("/left", handleLeft);
  server.on("/right", handleRight);
  server.on("/rollforward", handleRollForward);
  server.on("/rollbackward", handleRollBackward);
  server.on("/stop", handleStop);
  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("Web Server Started");
}

void loop() {
  server.handleClient();

  if (moveCommand != 0) {
    updateMove();
  }
}
