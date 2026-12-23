
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

// ==========================================
// PIN CONFIGURATION
// ==========================================

#define DHT_PIN 4
#define DHT_TYPE DHT22

#define SDA_PIN 21
#define SCL_PIN 22

#define POT_PIN 34
#define LED_PIN 25
#define BUZZER_PIN 26

// ==========================================
// THRESHOLD VALUES
// ==========================================

#define TEMP_LIMIT 75.0
#define LOAD_LIMIT 85.0
#define VIBRATION_LIMIT 5.0
#define MPU_TEMP_LIMIT 70.0

// ==========================================
// VIBRATION AVERAGING
// ==========================================

#define SAMPLE_COUNT 10
#define SAMPLE_DELAY 10

// ==========================================
// OLED CONFIGURATION
// ==========================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// ==========================================
// SENSOR OBJECTS
// ==========================================

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_MPU6050 mpu;

// ==========================================
// SENSOR STATUS
// ==========================================

bool mpuAvailable = false;
bool oledAvailable = false;
bool buzzerAvailable = false;

bool dhtTempValid = false;
bool dhtHumidityValid = false;

// ==========================================
// SENSOR VARIABLES
// ==========================================

float temperature = 0.0;
float humidity = 0.0;
float load = 0.0;
float vibration = 0.0;
float mpuTemperature = 0.0;

float healthScore = 100.0;

String machineStatus = "NORMAL";

// ==========================================
// ALERT VARIABLES
// ==========================================

bool temperatureAlert = false;
bool loadAlert = false;
bool vibrationAlert = false;
bool mpuTemperatureAlert = false;

int abnormalCount = 0;

// Four possible abnormal conditions
String faultNames[4];
String actionLines1[4];
String actionLines2[4];

float faultValues[4];
float faultLimits[4];

// ==========================================
// HEALTH SCORE FUNCTIONS
// ==========================================

float calculateTemperatureScore(float temp) {

  if (temp <= 40) return 100;
  if (temp >= 80) return 0;

  return 100 - ((temp - 40) / 40.0 * 100);
}

float calculateVibrationScore(float vib) {

  if (vib <= 1) return 100;
  if (vib >= 6) return 0;

  return 100 - ((vib - 1) / 5.0 * 100);
}

float calculateLoadScore(float loadValue) {

  if (loadValue <= 50) return 100;
  if (loadValue >= 100) return 0;

  return 100 - ((loadValue - 50) / 50.0 * 100);
}

void calculateHealthScore() {

  float tempScore =
    calculateTemperatureScore(temperature);

  float vibrationScore =
    calculateVibrationScore(vibration);

  float loadScore =
    calculateLoadScore(load);

  float mpuTempScore =
    calculateTemperatureScore(mpuTemperature);

  // Weighted health score
  healthScore =
    (tempScore * 0.25) +
    (vibrationScore * 0.35) +
    (loadScore * 0.25) +
    (mpuTempScore * 0.15);

  healthScore = constrain(healthScore, 0, 100);

  if (healthScore >= 80) {
    machineStatus = "NORMAL";
  }
  else if (healthScore >= 50) {
    machineStatus = "WARNING";
  }
  else {
    machineStatus = "CRITICAL";
  }
}

// ==========================================
// READ DHT22 SENSOR
// ==========================================

void readDHTSensor() {

  float newTemperature = dht.readTemperature();
  float newHumidity = dht.readHumidity();

  dhtTempValid = !isnan(newTemperature);
  dhtHumidityValid = !isnan(newHumidity);

  if (dhtTempValid) {
    temperature = newTemperature;
  }

  if (dhtHumidityValid) {
    humidity = newHumidity;
  }
}

// ==========================================
// READ LOAD SENSOR
// ==========================================

void readLoadSensor() {

  int potValue = analogRead(POT_PIN);

  load = (potValue / 4095.0) * 100.0;
}

// ==========================================
// READ MPU6050 AND AVERAGE VIBRATION
// ==========================================

void readMPU6050() {

  if (!mpuAvailable) {
    vibration = 0;
    return;
  }

  float totalVibration = 0;

  float latestTemperature = mpuTemperature;

  for (int i = 0; i < SAMPLE_COUNT; i++) {

    sensors_event_t accel;
    sensors_event_t gyro;
    sensors_event_t tempEvent;

    mpu.getEvent(
      &accel,
      &gyro,
      &tempEvent
    );

    // Calculate acceleration magnitude

    float magnitude = sqrt(
                        accel.acceleration.x * accel.acceleration.x +
                        accel.acceleration.y * accel.acceleration.y +
                        accel.acceleration.z * accel.acceleration.z
                      );

    // Calculate deviation from gravity

    float currentVibration =
      fabs(magnitude - 9.80665);

    totalVibration += currentVibration;

    latestTemperature = tempEvent.temperature;

    delay(SAMPLE_DELAY);
  }

  // Average vibration over 10 readings

  vibration = totalVibration / SAMPLE_COUNT;

  mpuTemperature = latestTemperature;
}

// ==========================================
// READ ALL SENSORS
// ==========================================

void readSensors() {

  readDHTSensor();

  readLoadSensor();

  readMPU6050();
}

// ==========================================
// IDENTIFY ABNORMAL CONDITIONS
// ==========================================

void checkAlerts() {

  temperatureAlert =
    dhtTempValid && temperature > TEMP_LIMIT;

  loadAlert =
    load > LOAD_LIMIT;

  vibrationAlert =
    mpuAvailable && vibration > VIBRATION_LIMIT;

  mpuTemperatureAlert =
    mpuAvailable && mpuTemperature > MPU_TEMP_LIMIT;

  abnormalCount = 0;

  // TEMPERATURE ALERT

  if (temperatureAlert) {

    faultNames[abnormalCount] =
      "HIGH TEMPERATURE";

    actionLines1[abnormalCount] =
      "CHECK COOLING";

    actionLines2[abnormalCount] =
      "AND AIRFLOW";

    faultValues[abnormalCount] =
      temperature;

    faultLimits[abnormalCount] =
      TEMP_LIMIT;

    abnormalCount++;
  }

  // LOAD ALERT

  if (loadAlert) {

    faultNames[abnormalCount] =
      "HIGH MACHINE LOAD";

    actionLines1[abnormalCount] =
      "REDUCE MACHINE";

    actionLines2[abnormalCount] =
      "LOAD";

    faultValues[abnormalCount] =
      load;

    faultLimits[abnormalCount] =
      LOAD_LIMIT;

    abnormalCount++;
  }

  // VIBRATION ALERT

  if (vibrationAlert) {

    faultNames[abnormalCount] =
      "HIGH VIBRATION";

    actionLines1[abnormalCount] =
      "CHECK BEARINGS";

    actionLines2[abnormalCount] =
      "AND ALIGNMENT";

    faultValues[abnormalCount] =
      vibration;

    faultLimits[abnormalCount] =
      VIBRATION_LIMIT;

    abnormalCount++;
  }

  // MPU6050 TEMPERATURE ALERT

  if (mpuTemperatureAlert) {

    faultNames[abnormalCount] =
      "MPU TEMP HIGH";

    actionLines1[abnormalCount] =
      "CHECK SENSOR";

    actionLines2[abnormalCount] =
      "HEATING AND WIRING";

    faultValues[abnormalCount] =
      mpuTemperature;

    faultLimits[abnormalCount] =
      MPU_TEMP_LIMIT;

    abnormalCount++;
  }

  // LED: ON IF ONE OR MORE CONDITIONS ARE ABNORMAL

  if (abnormalCount >= 1) {
    digitalWrite(LED_PIN, HIGH);
  }
  else {
    digitalWrite(LED_PIN, LOW);
  }

  // BUZZER: ON IF TWO OR MORE CONDITIONS ARE ABNORMAL

  if (buzzerAvailable) {

    if (abnormalCount >= 2) {
      ledcWriteTone(BUZZER_PIN, 2000);
    }
    else {
      ledcWriteTone(BUZZER_PIN, 0);
    }
  }
}

// ==========================================
// OLED SUMMARY DISPLAY
// ==========================================

void showSummary() {

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("INDUSTRIAL MONITOR");

  display.println("---------------------");

  display.print("DHT Temp: ");

  if (dhtTempValid) {
    display.print(temperature, 1);
    display.println(" C");
  }
  else {
    display.println("SENSOR ERROR");
  }

  display.print("Load: ");
  display.print(load, 1);
  display.println(" %");

  display.print("Vibration: ");
  display.println(vibration, 2);

  display.print("MPU Temp: ");
  display.print(mpuTemperature, 1);
  display.println(" C");

  display.print("Health: ");
  display.print(healthScore, 1);
  display.println("%");

  display.print("Faults: ");
  display.println(abnormalCount);

  display.display();
}

// ==========================================
// OLED ABNORMAL CONDITION DISPLAY
// ==========================================

void showFault(int index) {

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);

  display.println("PROBLEM DETECTED");

  display.println("---------------------");

  display.println(faultNames[index]);

  display.print("Value: ");
  display.println(faultValues[index], 2);

  display.print("Limit: ");
  display.println(faultLimits[index], 2);

  display.println("ACTION:");

  display.println(actionLines1[index]);

  display.println(actionLines2[index]);

  display.display();
}

// ==========================================
// UPDATE OLED
// ==========================================

void updateOLED() {

  if (!oledAvailable) {
    return;
  }

  if (abnormalCount == 0) {
    showSummary();
    return;
  }

  // Show summary and rotate through all faults
  // Each page remains visible for 3 seconds.

  int page =
    (millis() / 3000) % (abnormalCount + 1);

  if (page == 0) {
    showSummary();
  }
  else {
    showFault(page - 1);
  }
}

// ==========================================
// SERIAL MONITOR OUTPUT
// ==========================================

void printSerialData() {

  Serial.println();

  Serial.println("====== MACHINE MONITORING ======");

  Serial.print("DHT Temperature: ");

  if (dhtTempValid) {
    Serial.print(temperature, 2);
    Serial.println(" C");
  }
  else {
    Serial.println("SENSOR ERROR");
  }

  Serial.print("Humidity: ");

  if (dhtHumidityValid) {
    Serial.print(humidity, 2);
    Serial.println(" %");
  }
  else {
    Serial.println("SENSOR ERROR");
  }

  Serial.print("Load: ");
  Serial.print(load, 2);
  Serial.println(" %");

  Serial.print("Vibration Average: ");
  Serial.print(vibration, 2);
  Serial.println(" m/s2");

  Serial.print("MPU6050 Temperature: ");
  Serial.print(mpuTemperature, 2);
  Serial.println(" C");

  Serial.print("Health Score: ");
  Serial.print(healthScore, 2);
  Serial.println("%");

  Serial.println();

  // INDIVIDUAL SENSOR STATUS

  Serial.println("====== SENSOR STATUS ======");

  Serial.print("DHT22 Temperature: ");
  Serial.println(
    temperatureAlert ? "ABNORMAL" : "NORMAL"
  );

  Serial.print("Machine Load: ");
  Serial.println(
    loadAlert ? "ABNORMAL" : "NORMAL"
  );

  Serial.print("Vibration: ");
  Serial.println(
    vibrationAlert ? "ABNORMAL" : "NORMAL"
  );

  Serial.print("MPU6050 Temperature: ");
  Serial.println(
    mpuTemperatureAlert ? "ABNORMAL" : "NORMAL"
  );

  // FAULT DETAILS AND ACTIONS

  Serial.println();

  if (abnormalCount == 0) {

    Serial.println("MACHINE NORMAL");

    Serial.println(
      "No abnormal conditions detected."
    );
  }
  else {

    Serial.println("====== PROBLEMS DETECTED ======");

    for (int i = 0; i < abnormalCount; i++) {

      Serial.println();

      Serial.print("Problem ");
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.println(faultNames[i]);

      Serial.print("Current Value: ");
      Serial.println(faultValues[i], 2);

      Serial.print("Threshold: ");
      Serial.println(faultLimits[i], 2);

      Serial.print("RECOMMENDED ACTION: ");

      Serial.print(actionLines1[i]);

      Serial.print(" ");

      Serial.println(actionLines2[i]);
    }
  }

  // FINAL STATUS

  Serial.println();

  Serial.print("Machine Status: ");
  Serial.println(machineStatus);

  Serial.print("Abnormal Conditions: ");
  Serial.println(abnormalCount);

  Serial.print("LED: ");
  Serial.println(
    abnormalCount >= 1 ? "ON" : "OFF"
  );

  Serial.print("BUZZER: ");
  Serial.println(
    abnormalCount >= 2 ? "ON" : "OFF"
  );

  Serial.println("================================");
}

// ==========================================
// SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(POT_PIN, INPUT);

  digitalWrite(LED_PIN, LOW);

  // Start DHT22

  dht.begin();

  // Start I2C

  Wire.begin(SDA_PIN, SCL_PIN);

  // Start MPU6050

  if (mpu.begin()) {

    mpuAvailable = true;

    Serial.println("MPU6050 Connected");

    mpu.setAccelerometerRange(
      MPU6050_RANGE_8_G
    );

    mpu.setGyroRange(
      MPU6050_RANGE_500_DEG
    );

    mpu.setFilterBandwidth(
      MPU6050_BAND_21_HZ
    );
  }
  else {

    mpuAvailable = false;

    Serial.println("MPU6050 Not Found");
  }

  // Start OLED

  if (display.begin(
        SSD1306_SWITCHCAPVCC,
        0x3C
      )) {

    oledAvailable = true;

    Serial.println("OLED Connected");
  }
  else {

    oledAvailable = false;

    Serial.println("OLED Not Found");
  }

  // Start passive buzzer
  // ESP32 Arduino Core 3.x

  buzzerAvailable = ledcAttach(
                      BUZZER_PIN,
                      2000,
                      8
                    );

  if (buzzerAvailable) {

    ledcWriteTone(BUZZER_PIN, 0);

    Serial.println("Buzzer Ready");
  }
  else {

    Serial.println("Buzzer Setup Failed");
  }

  delay(2000);

  Serial.println();
  Serial.println("INDUSTRIAL IoT MONITORING STARTED");
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

  // Read sensors

  readSensors();

  // Calculate health

  calculateHealthScore();

  // Identify abnormal conditions

  checkAlerts();

  // Update OLED

  updateOLED();

  // Display detailed information

  printSerialData();

  delay(1000);
}
