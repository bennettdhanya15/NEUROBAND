#include <Wire.h>
#include "MAX30105.h"
#include "heartRate.h"   // From SparkFun MAX3010x library

MAX30105 particleSensor;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);  // SDA=21, SCL=22 for ESP32

  // ---------- Initialize MAX30102 at 0x57 ----------
  if (!particleSensor.begin(Wire, I2C_SPEED_STANDARD, 0x57)) {
    Serial.println("❌ MAX30102 not found at 0x57. Check wiring!");
    while (1);
  }
  Serial.println("✅ MAX30102 initialized at 0x57");

  // Configure MAX30102 with default settings
  particleSensor.setup();  
}

void loop() {
  // ----- Read IR & RED values -----
  long irValue = particleSensor.getIR();
  long redValue = particleSensor.getRed();

  Serial.print("📌 IR = ");
  Serial.print(irValue);
  Serial.print("   RED = ");
  Serial.println(redValue);

  // ----- Heart rate detection -----
  if (checkForBeat(irValue)) {
    static int beatAvg = 0;
    static int beatsPerMinute;
    static long lastBeat = 0;

    long delta = millis() - lastBeat;
    lastBeat = millis();

    beatsPerMinute = 60 / (delta / 1000.0);

    if (beatsPerMinute > 20 && beatsPerMinute < 255) {
      beatAvg = (beatAvg * 3 + beatsPerMinute) / 4;
      Serial.print("💓 Heart Rate (BPM): ");
      Serial.println(beatAvg);
    }
  }

  delay(1000);
}
