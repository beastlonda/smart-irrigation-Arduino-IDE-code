#include <ModbusMaster.h>

#define MAX485_DE 4
#define MAX485_RE 4

ModbusMaster node;

// Enable RS485 Transmission
void preTransmission() {
  digitalWrite(MAX485_DE, HIGH);
  digitalWrite(MAX485_RE, HIGH);
}

// Disable RS485 Transmission (Receive mode)
void postTransmission() {
  digitalWrite(MAX485_DE, LOW);
  digitalWrite(MAX485_RE, LOW);
}

void setup() {
  Serial.begin(115200);

  // RX = 16, TX = 17 (ESP32 Serial2)
  Serial2.begin(4800, SERIAL_8N1, 16, 17);

  pinMode(MAX485_DE, OUTPUT);
  pinMode(MAX485_RE, OUTPUT);

  digitalWrite(MAX485_DE, LOW);
  digitalWrite(MAX485_RE, LOW);

  // Modbus ID = 1
  node.begin(1, Serial2);

  node.preTransmission(preTransmission);
  node.postTransmission(postTransmission);

  Serial.println("=== NPK SENSOR READING ===");
}

void loop() {

  // Start from register 0x001E (30) → N, P, K
  uint8_t result = node.readHoldingRegisters(30, 3);

  if (result == node.ku8MBSuccess) {

    // Raw values
    int rawN = node.getResponseBuffer(0); // 0x1E
    int rawP = node.getResponseBuffer(1); // 0x1F
    int rawK = node.getResponseBuffer(2); // 0x20

    // Some sensors need scaling (/10), adjust if needed
    float N = rawN;  // or rawN / 10.0;
    float P = rawP;  // or rawP / 10.0;
    float K = rawK;  // or rawK / 10.0;

    Serial.print("Nitrogen (N): ");
    Serial.println(N);

    Serial.print("Phosphorus (P): ");
    Serial.println(P);

    Serial.print("Potassium (K): ");
    Serial.println(K);

  } else {
    Serial.print("Modbus Error Code: ");
    Serial.println(result);
  }

  Serial.println("----------------------");
  delay(2000);
}